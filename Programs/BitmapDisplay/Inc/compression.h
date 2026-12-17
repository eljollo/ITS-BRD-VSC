#include <stdint.h>
#include <stdbool.h>
/**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.Num.: 2880211
 * @brief   Enthält Komprimierungsfunktionen, compressions.c enthält außerdem evtl.
 *          hilfsfunktionen, die von außerhalb des Moduls nicht aufgerufen werden können.
 *          folgende Bilder können komprimiert werden:
 ******************************************************************************
 */

/**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.Num.: 2880211
 * @brief   prüft, ob die Bildabmessungen also biWidth und biHeight, eine 
            Komprimierung notwendig machen
 * @param void
 * @retval isComp_necessary = false, gibt EOK zurück, falls keine Komprimierung nötig
           isComp_necessary = true, gibt IMG_SIZE_ERR zurück
 ******************************************************************************
 */ 
int is_compression_nessecary();
 
/**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.Num.: 2880211
 * @brief   prüft, ob die Bildabmessungen also biWidth und biHeight, eine 
            Komprimierung erlauben.
            wird aufgerufen, wenn Komprimierung notwendig ist
            (je nach retval von is_compression_nessecary() )
 * @param void
 * @retval isComp_possible = true gibt EOK zurück, falls komprimiert auf Display darstellbar.
           isComp_possible = false gibt sonst IMG_SIZE_ERROR zurück
 ******************************************************************************
 */
int is_compression_possible();

//Konstante für box-Array-Definition (da kein malloc-verwendet wird und variable-length mit compile-time-Werten nicht möglich)
#define BOX_MAX 5
//five_guys_column_number
#define MAX_SOURCE_WIDTH (LCD_X_MAXPIXEL * BOX_MAX)

/**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.Num.: 2880211
 * @brief   Aufrufen, wenn is_compression_possible(...) True zurückgibt, 
            jeweils vor Befüllung von Zeilenspeicher-Array five_guys 
           initialisierung von Variablen. Berechnet Komprimierungsfaktor.
 * @param  LONG biWidth, biHeight-Werte aus Info-header
 * @retval EOK
 ******************************************************************************
 */
int compression_init();

/**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.Num.: 2880211
 * @brief   berechnet Grenzwert für bmp_row-Zeilenarray, 
            ab dem die restlichen Werte mit Hintergrundfarbe befüllt werden sollen.
 * @param  void
 * @retval uint16_t compression-output-width, also den berechneten Grenzwert
 ******************************************************************************
 */
uint16_t compression_output_width(void);

/**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.Num.: 2880211
 * @brief   Wird vor jeder farbberechnung/Befüllung mit Pixelwerten aufgerufen
            Setzt alle Werte des box-Arrays auf 0, sowie box_width und scale 
            anhand des zu komprimierenden Bildes(ggf. überflüssig)
 * @param void
 * @retval EOK
 ******************************************************************************
 */
int init_box_values();

/**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.Num.: 2880211
 * @brief   setzt alle Werte in five_guys-Array auf 0.
            wird vor jedem Aufruf von fill_five_guys aufgerufen, 
            sowie von compression_init()
 * @param void
 * @retval EOK
 ******************************************************************************
 */
 int init_five_guys();

/**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.Num.: 2880211
 * @brief   Speichert 16Bit-Farbwerte der Pixel von maximal 5 Zeilen der Bitmap in five-guys-Array.
            Wird vor jeder Befüllung des Arrays zur zeilenweisen Display-Darstellung aufgerufen.

 * @param  bool *bm_finished
 * @retval error-Constant, bzw. EOK
 ******************************************************************************
 */
 int fill_five_guys(bool *bm_finished, uint8_t *rows_filled);

 /**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.Num.: 2880211
 * @brief   verteilt Farbwerte aus five-guys-ZeilenArray auf box-Array
 * @param box_width berrechneter Wert anhand von Skalierungsfaktor
          dieser legt die Anzahl der verwendeten Elemente des box-Arrays fest,
          also bei box_width=4, werden nur die Elemente innerhalb des 4*4-Bereiches 
          (von box[0][0] ausgehend) befüllt.
 * @retval EOK
 ******************************************************************************
 */
 int five_guys_to_box(uint8_t box_width);
/**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.Num.: 2880211
 * @brief   ermittelt durch bitshift-Operationen auf übergebenem uint16_t-farbwert
            den Wert des gewünschten farbanteils.
 * @param uint16_t-Wert aus box-Array: box[i][j], char 'r', 'g' oder 'b' für gesuchten Anteil
 * @retval Anteil des gewünschten Farbwerts
 ******************************************************************************
 */
 int get_rgb_share(uint16_t color, char rgb);
 //constants for bitshift-Operations:
 #define REDSHARE_SHIFT 11
 #define GREEMSHARE_SHIFT1 5
 #define RED__BLUE_SHARE_AND_MASK 0x1F 
 #define GREENSHARE_AND_MASK 0x3F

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
 uint8_t calculate_avgcolor_index();

 /**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.Num.: 2880211
 * @brief   durchläuft five_guys-Array.
            Gibt pro Aufruf den Index der Farbe zurück, welche bei der Berechnung mit den jeweiligen box-Array-Werten 
            zurückgegeben wird.
            Erhöht nach jedem Aufruf five_guys_x_offset
 * @param void
 * @retval index des berechneten Farbwerts in palette-Array
 ******************************************************************************
 */
uint8_t compress_pixels_to_color ();