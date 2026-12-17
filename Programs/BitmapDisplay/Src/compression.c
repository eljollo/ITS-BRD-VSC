#ifndef COMPRESSION_H
#include "../Inc/compression.h"
#endif
#include <LCD_general.h>
#include "../Inc/BMP_types.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include "../Inc/headers.h"
#include "../Inc/input.h"
#include "../Inc/errorhandler.h" 
#include "../Inc/color_handling_tom.h"

/**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.Num.: 2880211
 * @brief   prüft, ob die Bildabmessungen also biWidth und biHeight, eine 
            Komprimierung notwendig machen
 * @param LONG biWidth, LONG biHeight
 * @retval is_comp_necessary = false, gibt EOK zurück, falls keine Komprimierung nötig
           is_comp_necessary = true, gibt IMG_SIZE_ERR zurück
 ******************************************************************************
 */ 
int is_compression_nessecary() {
    BITMAPINFOHEADER info_hdr_c;
    get_info_hdr(&info_hdr_c);
    bool is_comp_necessary = false;
    is_comp_necessary = (info_hdr_c.biHeight > LCD_Y_MAXPIXEL) || ( info_hdr_c.biWidth> LCD_X_MAXPIXEL);
    if (is_comp_necessary) {
        return IMG_SIZE_ERR;
    }
    return EOK;
}

//evtl. diese funktion in headercheck-/headers-Modul packen
//wird aufgerufen, wenn is_compression_necessary = IMG_SIZE_ERR 
int is_compression_possible() {
    BITMAPINFOHEADER info_hdr_cp;
    get_info_hdr(&info_hdr_cp);
    bool is_comp_possible = false;
    is_comp_possible = (info_hdr_cp.biHeight <= LCD_Y_MAXPIXEL*BOX_MAX) && (info_hdr_cp.biWidth <= LCD_X_MAXPIXEL*BOX_MAX);
    if (is_comp_possible) {
        return COMP_SUPPORTED;
    }
    return UNSUPPORTED_FORMAT_ERR;
}


/*anzahl der zu befüllenden Zeilen in box-Array, d.h. Komprimierungsfaktor
 (bedeutet, wenn dieser z.b. 4 ist, dann werden 4/5 zeilen des five_guys-Arrays befüllt)
 die übergebene Anzahl an zeilen wird quasi zu einer zusammengefasst bei der Komprimierung*/
uint16_t box_width;

//deklaration in c-file, da variablen nur von funktionen aus diesem Modul genutzt werden (sollen)
//box-Array wird mit maximaler mögl. Länge definiert, weil Array-Größe zu compile-time feststehen muss
static uint16_t box[BOX_MAX][BOX_MAX];
static uint16_t five_guys[BOX_MAX][MAX_SOURCE_WIDTH];
static uint16_t five_guys_x_offset;

/**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.Num.: 2880211
 * @brief   Aufrufen, wenn is_compression_possible(...) True zurückgibt, 
            jeweils vor Befüllung von Zeilenspeicher-Array five_guys 
           initialisierung von Variablen. Berechnet Komprimierungsfaktor.
 * @param  void
 * @retval COMP_CASE oder error-Constant
 ******************************************************************************
 */

//lokale vergleichsfunktion, für Bestimmung von Komprimierungsfaktor benötigt
static uint32_t  min(uint32_t param1, uint32_t param2) {
    return (param1 < param2) ? param2 : param1;
}

//breite der zu komprimierenden Bitmap in Pixeln. Hilfsvariable
static uint32_t source_width_px;
static uint32_t source_height_px;
static uint32_t rle_column;
static uint32_t rle_row;
//anzahl "leerer Zeilen nach delta offset", 
static uint32_t rle_pending_blank_rows;
static bool rle_finished;

static uint8_t five_guys_rows_filled;
static uint8_t box_valid_columns;

int compression_init(void)  {
    BITMAPINFOHEADER info_hdr;
    RETURN_ON_ERROR(get_info_hdr(&info_hdr));
    source_width_px = (uint32_t)info_hdr.biWidth;
    source_height_px = (uint32_t)info_hdr.biHeight;

    //berechnungen erklären
    uint32_t factor_x = (source_width_px + LCD_X_MAXPIXEL - 1U) / LCD_X_MAXPIXEL;
    uint32_t factor_y = (source_height_px + LCD_Y_MAXPIXEL - 1U) / LCD_Y_MAXPIXEL;

    box_width = (uint16_t)min(factor_x, factor_y);
    CHECK_OR_RETURN(box_width > 0 && box_width <= BOX_MAX, UNSUPPORTED_FORMAT_ERR);
    CHECK_OR_RETURN(source_width_px <= MAX_SOURCE_WIDTH, UNSUPPORTED_FORMAT_ERR);

    rle_column = 0;
    rle_row = 0;
    rle_pending_blank_rows = 0;
    rle_finished = false;
    five_guys_x_offset = 0;
    five_guys_rows_filled = 0;

    return COMP_CASE;
}

/**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.Num.: 2880211
 * @brief   berechnet Grenzwert für bmp_row-Zeilenarray, 
            ab dem die restlichen Werte mit Hintergrundfarbe befüllt werden sollen.
            Wird in fill_bmp_row_compressed() aufgerufen
 * @param  void
 * @retval uint16_t compression-output-width, also den berechneten Grenzwert
 ******************************************************************************
 */
uint16_t compression_output_width(void) {
    //erklären wie berechnung funktioniert in docs ggf.
    return (uint16_t)((source_width_px + box_width - 1U) / box_width);
    }

/**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.Num.: 2880211
 * @brief   Wird vor jeder Befüllung mit Pixelwerten aufgerufen
            Setzt alle Werte des box-Arrays auf 0, um Fehler bei der Farbwertberechnung
            zu vermeiden.
            Durchläuft box zeilenweise
 * @param void
 * @retval EOK oder errorhandling-Konstante
 ******************************************************************************
 */
int init_box_values() {
    for (uint8_t i=0; i< BOX_MAX; i++) {
        for (uint8_t j=0; j<BOX_MAX; j++) {
            RETURN_ON_ERROR(box[i][j] = 0);
        }
    }
    return EOK;
}

/**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.Num.: 2880211
 * @brief   setzt alle Werte in five_guys-Array auf 0.
            wird vor jedem Aufruf von fill_five_guys aufgerufen.
 * @param void
 * @retval EOK
 ******************************************************************************
 */
int init_five_guys() {
    for (uint8_t row = 0; row < BOX_MAX; row++) {
        for (uint16_t column = 0; column < MAX_SOURCE_WIDTH; column++) {
            five_guys[row][column] = 0;
        }
    }
    return EOK;
}

/**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.Num.: 2880211
 * @brief   hilfsfunktionen für fill_five_guys
 * @param ...
 ******************************************************************************
 */

 //hilfsfuntion. liest, nächstes byte und schreibt gelesenen Wert an übergebene adresse
 static int read_required_byte(int *value)  {
    *value = nxt_chr();
    CHECK_OR_RETURN(*value != EOF, READ_ERR);
    return EOK;
}

//hilfsfunktion existiert für korrektes handling von delta-escape-Fällen
//liest pro Aufruf nächste Zeile der zu komprimierenden Bitmap ein, und schreibt diese an übergebene destination(bei aufruf five_guys übergeben)
static int decode_next_rle8_row(uint16_t *destination, bool *row_valid, bool *finished) {
    CHECK_OR_RETURN(destination != NULL && row_valid != NULL && finished != NULL, INTERNAL_ERR);
    CHECK_OR_RETURN(palette_size > 0, COL_TAB_ERR);

    for (uint32_t column = 0; column < source_width_px; column++) {
        destination[column] = palette[0];
    }

    *row_valid = false;
    *finished = false; 

    if (rle_finished) {
        *finished = true;
        return EOK;
    }
    
    //sorgt für Rückgabe leerer Zeile im Delta-Offset-Fall
    if (rle_pending_blank_rows > 0) {
        CHECK_OR_RETURN(rle_row < source_height_px, FORMAT_ERR);
        rle_pending_blank_rows--;
        rle_row++;
        *row_valid = true;
        return EOK;
    }

    while (true) {
        int byte1;
        int byte2;

        RETURN_ON_ERROR(read_required_byte(&byte1));
        RETURN_ON_ERROR(read_required_byte(&byte2));
        
        if (byte1 != 0) {
            CHECK_OR_RETURN((uint32_t)byte2 < palette_size, COL_TAB_ERR);
            CHECK_OR_RETURN(
                rle_row < source_height_px &&
                    rle_column <= source_width_px &&
                    (uint32_t)byte1 <= source_width_px - rle_column,
                FORMAT_ERR);

            for (int i = 0; i < byte1; i++) {
                destination[rle_column++] = palette[byte2];
            }

            *row_valid = true;
            continue;
        }
        switch (byte2) {
            case 0:
                CHECK_OR_RETURN(rle_row < source_height_px, FORMAT_ERR);
                rle_column = 0;
                rle_row++;
                *row_valid = true;
                return EOK;
                break;
            case 1:
                rle_finished = true;
                *finished = true;
                return EOK;
                break;
            case 2:
                int delta_x = 0;
                int delta_y = 0;

                RETURN_ON_ERROR(read_required_byte(&delta_x));
                RETURN_ON_ERROR(read_required_byte(&delta_y));

                CHECK_OR_RETURN(rle_row < source_height_px &&
                                (uint32_t)delta_x <= source_width_px - rle_column &&
                                (uint32_t)delta_y <= source_height_px - rle_row,
                                FORMAT_ERR);

                rle_column += (uint32_t)delta_x;
                *row_valid = true;

                if (delta_y > 0) {
                    rle_pending_blank_rows = (uint32_t)delta_y - 1U;
                    rle_row++;
                    return EOK;
                }
                continue;
                break;
            default:
            uint32_t literal_count = (uint32_t)byte2;
        CHECK_OR_RETURN(rle_row < source_height_px &&
                        rle_column <= source_width_px &&
                        literal_count <= source_width_px - rle_column,
                    FORMAT_ERR);

        for (uint32_t i = 0; i < literal_count; i++) {
            int palette_index;
            RETURN_ON_ERROR(read_required_byte(&palette_index));
            CHECK_OR_RETURN((uint32_t)palette_index < palette_size, COL_TAB_ERR);
            destination[rle_column++] = palette[palette_index];
        }
        *row_valid = true;
        if ((literal_count & 1U) != 0U) {
            int padding_byte;
            RETURN_ON_ERROR(read_required_byte(&padding_byte));
        }
            }
            
        
    }
}
/**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.Num.: 2880211
 * @brief   Speichert 16Bit-Farbwerte der Pixel von maximal 5 Zeilen der Bitmap in five-guys-Array.
 * @param 
          (bedeutet, wenn dieser z.b. 4 ist, dann werden 4/5 zeilen des five_guys-Arrays befüllt)
          die übergebene Anzahl an zeilen wird quasi zu einer zusammengefasst bei der Komprimierung
 * @retval bool bm_finished, false, wenn dateiende (noch) nicht erreicht wurde.
 ******************************************************************************
 */
int fill_five_guys(bool *finished, uint8_t *rows_filled) {
    CHECK_OR_RETURN(finished != NULL && rows_filled != NULL, INTERNAL_ERR);
    *finished = false;
    *rows_filled = 0;
    five_guys_rows_filled = 0;
    five_guys_x_offset = 0;
    RETURN_ON_ERROR(init_five_guys());
    //NO-LINT, weil max. 5 Reihen ja in uint8_t passen?
    for (uint8_t row = 0; row < box_width; row++) {
        bool row_valid;
        bool stream_finished;
        RETURN_ON_ERROR(decode_next_rle8_row(five_guys[row], &row_valid, &stream_finished));
        if (row_valid) {
            (*rows_filled)++;
        }
        if (stream_finished) {
            *finished = true;
            break;
        }
        CHECK_OR_RETURN(row_valid, INTERNAL_ERR);
    }
    five_guys_rows_filled = *rows_filled;
    return EOK;
}

 /**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.Num.: 2880211
 * @brief   verteilt Farbwerte aus five-guys-ZeilenArray auf box-Array
 * @param box_width berrechneter Wert anhand von Skalierungsfaktor
          dieser legt die Anzahl der verwendeten Elemente des box-Arrays fest,
          also bei box_width=4, werden nur die Elemente innerhalb des 4*4-Bereiches 
          (von box[0][0] ausgehend) befüllt.
 * @retval EOK oder error-Konstante
 ******************************************************************************
 */
int five_guys_to_box(uint8_t width) {
    RETURN_ON_ERROR(init_box_values());
    CHECK_OR_RETURN(five_guys_rows_filled > 0, INDEX_ERR);
    CHECK_OR_RETURN(five_guys_x_offset < source_width_px, INDEX_ERR);

    uint32_t remaining_columns = source_width_px - five_guys_x_offset;
    box_valid_columns = (remaining_columns < width)
                            ? (uint8_t)remaining_columns
                            : width;

    for (uint8_t row = 0; row < five_guys_rows_filled; row++) {
        for (uint8_t column = 0; column < box_valid_columns; column++) {
            box[row][column] =
                five_guys[row][five_guys_x_offset + column];
        }
    }

    five_guys_x_offset += width;
    return EOK;
}

/**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.Num.: 2880211
 * @brief   ermittelt durch bitshift-Operationen auf übergebenem uint16_t-farbwert
            den Wert des gewünschten farbanteils.
 * @param uint16_t-Wert aus box-Array: box[i][j], shift-Konstante für benötigten Farbanteil.
 * @retval farbanteil oder fehlerwert
 ******************************************************************************
 */
 int get_rgb_share(uint16_t color, char rgb) {
    switch (rgb) {
        case 'r':
            return (uint8_t)((color >> REDSHARE_SHIFT) & RED__BLUE_SHARE_AND_MASK);
        case 'g':
            return (uint8_t)((color >> GREEMSHARE_SHIFT1) & GREENSHARE_AND_MASK);
        case 'b':
            return (uint8_t)(color & RED__BLUE_SHARE_AND_MASK);
        default:
            return INTERNAL_ERR;
    }
 }

 /**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.Num.: 2880211
 * @brief   berechnet jeweils Mittelwerte der Farbwerte aus box-Array.
            Neue Farbe ist (Rot_Mittelwert, Gruen_Mittelwert, Blau_Mittelwert),
            deren Index im Farbpaletten-Array zurückgegeben wird.
 * @param void
 * @retval comp_color
 ******************************************************************************
 */

 uint8_t calculate_avgcolor_index(void) {
    uint32_t red_sum = 0;
    uint32_t green_sum = 0;
    uint32_t blue_sum = 0;

    for (uint8_t row = 0; row < five_guys_rows_filled; row++) {
        for (uint8_t column = 0; column < box_valid_columns; column++) {
            red_sum += (uint32_t)get_rgb_share(box[row][column], 'r');
            green_sum += (uint32_t)get_rgb_share(box[row][column], 'g');
            blue_sum += (uint32_t)get_rgb_share(box[row][column], 'b');
        }
    }

    //anzahl genutzter pixel berechnen
    uint32_t pixel_count = (uint32_t)five_guys_rows_filled * box_valid_columns;
    CHECK_OR_RETURN(pixel_count > 0, INTERNAL_ERR);
    //durschnittswerte der einzelnen farbanteile berechnen:
    uint32_t red_avg = red_sum / pixel_count;
    uint32_t green_avg = green_sum / pixel_count;
    uint32_t blue_avg = blue_sum / pixel_count;
    //return make_color()
    uint32_t best_distance = UINT32_MAX;
    uint8_t best_index = 0;

    for (uint32_t i = 0; i < palette_size; i++) {
        int32_t red_diff = ((int32_t)get_rgb_share(palette[i], 'r') - (int32_t)red_avg) * 8;
        int32_t green_diff = ((int32_t)get_rgb_share(palette[i], 'g') - (int32_t)green_avg) * 4;
        int32_t blue_diff = ((int32_t)get_rgb_share(palette[i], 'b') - (int32_t)blue_avg) * 8;
        uint32_t distance = (uint32_t)((red_diff * red_diff) + (green_diff * green_diff) + (blue_diff * blue_diff));
        if (distance < best_distance) {
            best_distance = distance;
            best_index = (uint8_t)i;
        }
    }
    return best_index;
}

 /**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.Num.: 2880211
 * @brief   durchläuft five_guys-Array, das für aktuelle Zeile befüllt wurde.
            Gibt pro Aufruf den Index der Farbe zurück, welche bei der Berechnung mit den jeweiligen box-Array-Werten 
            zurückgegeben wird.
            Erhöht nach jedem Aufruf five_guys_x_offset
 * @param void
 * @retval index des berechneten Farbwerts in palette-Array
 ******************************************************************************
 */
uint8_t compress_pixels_to_color () {
    five_guys_to_box(box_width); //evtl. rückgabewert prüfen
    return calculate_avgcolor_index();
}