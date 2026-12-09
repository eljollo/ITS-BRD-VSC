#include "../Inc/compression.h"
#include <math.h>
#include <LCD_general.h>
#include <stdint.h>
#include "../Inc/errorhandler.h" 


int scale = 12; //platzhalter
int box_width;
int box_height;

void compression_init(void)
{
    box_width = (int)ceil(1.0 / scale);
    box_height = (int)ceil(1.0 / scale);
}

/**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.Num.: 2880211
 * @brief   Wird vor jeder farbberechnung/Befüllung mit Pixelwerten aufgerufen
            Setzt alle Werte des box-Arrays auf 0.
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