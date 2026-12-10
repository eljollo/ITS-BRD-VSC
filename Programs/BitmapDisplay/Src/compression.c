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
 * @brief   Wird vor jeder Befüllung mit Pixelwerten aufgerufen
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
            return (uint8_t)((color << GREEMSHARE_SHIFT1) >> GREEMSHARE_SHIFT2);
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
uint16_t get_avg_color(uint8_t red, uint8_t green, uint8_t blue) {
    uint16_t retval;
    return retval = ((red >> 3) << REDSHARE_SHIFT) | ((green >> 2) << GREEMSHARE_SHIFT1) | (blue >> 3); 
}

 uint8_t calculate_avgcolor_index() {
    uint8_t retval_index = 0;
    uint16_t red_avg = 0;
    uint16_t green_avg = 0;
    uint16_t blue_avg = 0;
    //addiert jeweils farbwerte der box-zusammen
    for (int i = 0; i < box_width; i++){
        for (int j=0; j<box_width; j++){
            red_avg = red_avg + get_rgb_share(box[i][j], 'r');
            green_avg = green_avg + get_rgb_share(box[i][j], 'g');
            blue_avg = blue_avg + get_rgb_share(box[i][j], 'b');
        }
    }
    //durchschnitte der einzelnen farbwerte berechnen
    red_avg = (uint8_t)red_avg/box_width;
    green_avg = (uint8_t)green_avg/box_width;
    blue_avg = (uint8_t)blue_avg/box_width;
    //calculate_color:
    //get_color_index_from farbpalette
    for (uint32_t i=0; i<palette_size; i++) {
        if (palette[i] == get_avg_color(red_avg, green_avg, blue_avg)){
            retval_index = palette[i];
            return retval_index;
        }
    }
    return retval_index; //default-/error-return
} 