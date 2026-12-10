#include "../Inc/compression.h"
#include <math.h>
#include <LCD_general.h>
#include <stdint.h>
#include "../Inc/errorhandler.h" 
#include "../Inc/color_handling_tom.h"


int scale = 12; //platzhalter
uint16_t box_width;


//box_width = (uint16_t)ceil(1.0 / scale);
//box_height = (uint16_t)ceil(1.0 / scale);


/**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.Num.: 2880211
 * @brief   Wird vor jeder farbberechnung/Befüllung mit Pixelwerten aufgerufen
            Setzt alle Werte des box-Arrays auf 0, um Fehler bei der Farbwertberechnung
            zu vermeiden.
            Durchläuft box zeilenweise
 * @param void
 * @retval EOK
 ******************************************************************************
 */
int init_box_values() {
    for (uint8_t i=0; i< BOX_MAX; i++) {
        for (uint8_t j=0; j<BOX_MAX; j++) {
            box[i][j] = 0;
        }
    }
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
            return (uint8_t)(color >> REDSHARE_SHIFT);
        case 'g':
            return (uint8_t)((color >> GREEMSHARE_SHIFT1) & 0x12); //nochmal prüfen, durch konstante ersetzen
        case 'b':
            return (uint8_t)((color << REDSHARE_SHIFT) >> REDSHARE_SHIFT);
        default:
            return -1;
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
//lokale hilfsfunktion zur farbermittlung aus Durchschnittswerten:


 uint8_t calculate_color_val() {
    uint8_t retval_index = 0;
    uint16_t red_average = 0;
    uint16_t green_average = 0;
    uint16_t blue_average = 0;
    uint16_t average_color = 0;
    //addiert jeweils farbwerte der box-zusammen
    for (int i = 0; i < box_width; i++){
        for (int j=0; j<box_width; j++){
            red_average = red_average + get_rgb_share(box[i][j], 'r');
            green_average = green_average + get_rgb_share(box[i][j], 'g');
            blue_average = blue_average + get_rgb_share(box[i][j], 'b');
        }
    }
    //durchschnitte der einzelnen farbwerte berechnen
    red_average = (uint8_t)red_average/box_width;
    green_average = (uint8_t)green_average/box_width;
    blue_average = (uint8_t)blue_average/box_width;
    //calculate_color:
    //get_color_index_from farbpalette
    for (uint32_t i=0; i<palette_size; i++) {
        if (palette[i] == average_color){
            retval_index = palette[i];
            return retval_index;
        }
    }
    return retval_index; //default-/error-return
} 