#include "BMP_types.h"
#include "LCD_GUI.h"
#include "LCD_general.h"
#include "MS_basetypes.h"
#include <colors.h>
#include <headercheck.h>
#include <stdbool.h>
#include <stdint.h>
/**
 ******************************************************************************
 * @file    bytesToDisplay.h
 * @author  Lasse Bruhn, Matr.-Nr.: 2880211
 * @brief   Gibt RLE_8-codiertes Bitmap-Bild Pixelweise/Zeilenweise auf Display aus.
            Bündelt Aufrufe von lcdGUI_drawPoint() (und evtl.) lcdGUI_clear())
            Enthält Funktionen zum Auslesen der Bytes im Pixelbereich
*
*           -  
 ******************************************************************************
 */

 /**
 ******************************************************************************
 *          
 *  @author  Lasse Bruhn, Matr.-Nr.: 2880211
 *  @brief   Parameter für GUI_drawPoint(). Enthält Koordinaten, an denen auf dem
             Display zuletzt mit drawPixel-Funktionen gezeichnet wurde.
             Quasi Ersatz für LcdGoToXY.
 ******************************************************************************
*/
static Coordinate display_go_to = { .x = (POINT) 0,  .y = (POINT) 0}; 

/**
 ******************************************************************************
 *          
 *  @author  Lasse Bruhn, Matr.-Nr.: 2880211
 *  @brief      prüft mit BITMAPINFOHEADER-Werten, ob aktuell verarbeitetes Bild(bzw. die Fläche in Pixeln davon)
                 zu groß für LCD-Display ist.
*   @param  int32_t bi_height, int32_t bi_width, ggf. als LONG-parameter annehmen und dann auf int32_t casten
*   @retval bool size_correct = false, wenn zu groß, sonst true
 ******************************************************************************
 */
 bool check_bitmap_size(LONG bi_height, LONG bi_width);

 /**
 ******************************************************************************
 *          
 *  @author  Lasse Bruhn, Matr.-Nr.: 2880211
 *  @brief      ruft check_bitmap_size(int32_t bi_height, int32_t bi_width) auf 
                und passt je nach return-Wert die Größe des darzustellenden Bildes an.
*   @param  int32_t bi_height, int32_t bi_width, ggf. als LONG-parameter annehmen und dann auf int32_t casten
*   @retval erstmal void
 ******************************************************************************
 */
int match_bitmap_size(LONG bi_height, LONG bi_width);

 /**
 ******************************************************************************
 *          
 *  @author  Lasse Bruhn, Matr.-Nr.: 2880211
 *  @brief      wird von draw_pixel() aufgerufen, wenn 1. gelesenes Byte nicht 0 ist.
                zeichnet anzahl der in byte1 angegebenen Pixel hintereinander(in zeile) in Farbe farbpalette[byte2] auf Display
*   @param  uint8_t byte1, uint8_t byte2
*   @retval erstmal void
 ******************************************************************************
 */
 int draw_pixel_encoded(uint8_t byte1, uint8_t byte2); 

 /**
 ******************************************************************************
 *          
 *  @author  Lasse Bruhn, Matr.-Nr.: 2880211
 *  @brief      wird von draw_pixel() aufgerufen, wenn 1. gelesenes Byte 0 ist.
                falls byte2 0,1 oder 2 ist, werden die jew. escape-Fälle umgesetzt.
                falls byte2 > 2, dann wird die entsprechende Anzahl an folgenden Bytes eingelesen, 
                und jew. ein Pixel auf das Display ausgegeben, der die Farbe farbpalette[(uint8_t)byte] hat.
*   @param  uint8_t byte2
*   @retval erstmal void
 ******************************************************************************
 */ 
 int draw_pixel_absolute(uint8_t byte2);

 /**
 ******************************************************************************
 *          
 *  @author  Lasse Bruhn, Matr.-Nr.: 2880211
 *  @brief   werden in draw_pixel_absolute() aufgerufen, 
             wenn byte2 den Wert des entsprechenden Escape-Falls(00, 01 oder 02) hat
*   @param  uint8_t byte2
*   @retval erstmal void
 ******************************************************************************
 */ 
//end of line
int draw_pixel_absolute00(void);   
//end of Bitmap (returns EOK and finishes display_bitmap_per_pixel()-Execution via the return-Statement)
int draw_pixel_absolute01(void);  
 /**
 ******************************************************************************
 *          
 *  @author  Lasse Bruhn, Matr.-Nr.: 2880211
 *  @brief   delta: The two bytes following the escape 
             contain unsigned values that indicate horizontal(Y) and vertical(x) offsets
             Bedeutet, dass hier die nächsten 2 Bytes gelesen werden, gecastet, 
             und dann lccGoto(X+(cast)horizontal_offset, Y+ (cast)vertical_offset) aufgerufen wird
*   @param  void
*   @retval erstmal void
 ******************************************************************************
 */ 
int draw_pixel_absolute02(void);   

 /**
 ******************************************************************************
 *          
 *  @author  Lasse Bruhn, Matr.-Nr.: 2880211
 *  @brief  Durchläuft Pixelbereich der BMP-Datei 
            liest per nxt_chr() zwei Bytes ein, castet diese jew. evtl. zu uint8_t und ruft, je nachdem wie diese sind, 
            entsprechend draw_pixel_encoded(uint8_t byte1, uint8_t byte2) oder draw_pixel_absolute(uint8_t byte2)
*   @param  void
*   @retval erstmal void
 ******************************************************************************
 */ 
 int draw_pixel(void);

 /**
 ******************************************************************************
 *          
 *  @author  Lasse Bruhn, Matr.-Nr.: 2880211
 *  @brief  
*   @retval ruft, je nach Wert von  distance_to_pixels, nxt_chr() auf, bis am Start des Pixelbereiches angelangt
 ******************************************************************************
*/
int travel_distance_to_pixelstart(void);

  /**
 ******************************************************************************
 *          
 *  @author  Lasse Bruhn, Matr.-Nr.: 2880211
 *  @brief  Gibt aktuell verarbeitetes Bild (pixelweise) auf LCD-Display aus.
            Ruft dafür die obigen Funktionen auf.
*   @param  void
*   @retval erstmal void
 ******************************************************************************
 */ 
int display_bitmap_per_pixel();