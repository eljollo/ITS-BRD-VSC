#include <stdint.h>
/**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.Num.: 2880211
 * @brief   Enthält Komprimierungsfunktionen, compressions.c enthält außerdem evtl.
 *          hilfsfunktionen, die von außerhalb des Moduls nicht aufgerufen werden können.
 *          folgende Bilder können komprimiert werden:
 ******************************************************************************
 */

//box-Array, wird für jede Komprimierung neu befüllt mit 
// uint16_t-farbwerten aus farbpalette von Pixeln.
//Wird jeweils mit Werten einer Farbe befüllt, für Mittelwertberechnung.
#define BOX_MAX 5
static uint16_t box[BOX_MAX][BOX_MAX];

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

/**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.Num.: 2880211
 * @brief   befüllt box-Array box_width-hoch2-mal mit Pixelfarbwerten
 *          ggf. separat implementieren für rle8 und uncompressed.
 * @param box_width berrechneter Wert anhand von Skalierungsfaktor
 * @retval EOK
 ******************************************************************************
 */
 int fill_box_values_absolute(int box_width);

/**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.Num.: 2880211
 * @brief   befüllt box-Array box_width-hoch2-mal mit Pixelfarbwerten.
 *          ggf. separat implementieren für rle8 und uncompressed.
 * @param box_width berrechneter Wert anhand von Skalierungsfaktor
 * @retval EOK
 ******************************************************************************
 */
 int fill_box_values_rle8(int box_width); 

/**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.Num.: 2880211
 * @brief   ruft, passend zum codierung(encoded/absolute), die jew. fill_box_values-
            Funktion auf
 * @param box_width berrechneter Wert anhand von Skalierungsfaktor
 * @retval EOK
 ******************************************************************************
 */
 int fill_box_values(int box_width);  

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
 #define GREEMSHARE_SHIFT2 10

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