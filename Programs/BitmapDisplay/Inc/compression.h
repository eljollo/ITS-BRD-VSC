#include <stdint.h>
/**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.Num.: 2880211
 * @brief   Enthält Komprimierungsfunktionen, compressions.c enthält außerdem evtl.
 *          hilfsfunktionen, die von außerhalb des Moduls nicht aufgerufen werden können.
 *          folgende Bilder k
 ******************************************************************************
 */


//box-Array, wird für jede Komprimierung neu befüllt mit Pixelwerten:
#define BOX_MAX 5
static uint8_t box[BOX_MAX][BOX_MAX];

/**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.Num.: 2880211
 * @brief   Wird vor jeder farbberechnung/Befüllung mit Pixelwerten aufgerufen
            Setzt alle Werte des box-Arrays auf 0.
 * @param void
 * @retval EOK
 ******************************************************************************
 */
int init_box_values();