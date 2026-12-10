#include "LCD_general.h"
#include "MS_basetypes.h"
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
            Komprimierung erlauben.
 * @param LONG biWidth, LONG biHeight
 * @retval bool isComp_possible = true, falls komprimiert auf Display darstellbar.
           Sonst false
 ******************************************************************************
 */
bool is_compression_possible(LONG biWidth, LONG biHeight);

//box-Array, wird für jede Komprimierung neu befüllt mit 
// uint16_t-farbwerten aus farbpalette von Pixeln.
//Wird jeweils mit Werten einer Farbe befüllt, für Mittelwertberechnung.
#define BOX_MAX 5
static uint16_t box[BOX_MAX][BOX_MAX];

//5Zeilen-ARRAY:
static uint16_t five_guys[BOX_MAX][LCD_X_MAXPIXEL];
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
 * @brief   Speichert 16Bit-Farbwerte der Pixel von 5 Zeilen der Bitmap in five-guys-Array.
 * @param box_width berrechneter Wert anhand von Skalierungsfaktor
 * @retval EOK
 ******************************************************************************
 */
 int fill_five_guys();  

 /**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.Num.: 2880211
 * @brief   verteilt Farbwerte aus five-guys-ZeilenArray auf box-Arrays mit Größe box_width
 * @param box_width berrechneter Wert anhand von Skalierungsfaktor
 * @retval EOK
 ******************************************************************************
 */
 int five_guys_to_boxes(uint8_t box_width);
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

