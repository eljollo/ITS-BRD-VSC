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
            wird aufgerufen, wenn Komprimierung notwendig ist
            (per Headercheck, oder in main prüfen)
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
uint16_t box[BOX_MAX][BOX_MAX];

//5Zeilen-ARRAY:
uint16_t five_guys[BOX_MAX][LCD_X_MAXPIXEL];
uint16_t five_guys_current_line = 0; //evtl. nicht benötigt
//wird am Ende von jedem Aufruf von five_guys_to_box() um box_width erhöht
uint16_t five_guys_x_offset = 0;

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
            wird vor jedem Aufruf von fill_five_guys aufgerufen.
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

 * @param uint8_t anzahl der zu befüllenden Zeilen, d.h. Komprimierungsfaktor
          (bedeutet, wenn dieser z.b. 4 ist, dann werden 4/5 zeilen des five_guys-Arrays befüllt)
          die übergebene Anzahl an zeilen wird quasi zu einer zusammengefasst bei der Komprimierung
 * @retval bool bm_finished, false, wenn dateiende (noch) nicht erreicht wurde.
 ******************************************************************************
 */
 bool fill_five_guys(uint16_t box_width);  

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