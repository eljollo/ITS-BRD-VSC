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
 #include "BMP_types.h"
#include "LCD_general.h"
#include "LCD_GUI.h"
 #include "MS_basetypes.h"
 #include "bytesToDisplay.h"
 #include "errorhandler.h"
#include "headercheck.h"
#include "input.h"
#include "colors.h"
#include "lcd.h"
#include <stdint.h>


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
 bool check_bitmap_size(LONG bi_height, LONG bi_width) {
    return ((LCD_X_MAXPIXEL >= bi_width) && (LCD_Y_MAXPIXEL >= bi_height));
 }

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
void match_bitmap_size(LONG bi_height, LONG bi_width) {
  if (check_bitmap_size(bi_height, bi_width) != true) {
    //bild verkleinern, d.h. komprimieren, oder nicht darstellbaren Teil abschneiden(in teilaufgabe a))
    info_hdr2.biWidth = LCD_X_MAXPIXEL;
    info_hdr2.biHeight = LCD_Y_MAXPIXEL;
  }
}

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
 void draw_pixel_encoded(uint8_t byte1, uint8_t byte2) {
  for (int i = 0; i<byte1; i++) {
    displayGoTo.x += i;
    displayGoTo.y += i;
    GUI_drawPoint(displayGoTo, farbpalette[byte2], DOT_PIXEL_1X1, DOT_FILL_RIGHTUP);
  }
 }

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
 void draw_pixel_absolute(uint8_t byte2) {
  switch (byte2) {
    case 0:
    draw_pixel_absolute00();
    break;
    case 1:
    draw_pixel_absolute01();
    break;
    case 2:
    draw_pixel_absolute02();
    break;
  }
  if (byte2 > 2) {
    for (int i = 0; i < byte2; i++) {
      uint8_t read_byte = nxt_chr();
      displayGoTo.x += i;
      displayGoTo.y += i;
      GUI_drawPoint(displayGoTo, farbpalette[read_byte], DOT_PIXEL_1X1, DOT_FILL_RIGHTUP);
      //lcdGotoXY(displayGoTo.x, displayGoTo.y); //für draw-Funktionen benötigt?
    }
  }
 }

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
void draw_pixel_absolute00(void) {}  
//end of Bitmap (returns EOK and finishes display_bitmap_per_pixel()-Execution via the return-Statement)
void draw_pixel_absolute01(void) {}  
 /**
 ******************************************************************************
 *          
 *  @author  Lasse Bruhn, Matr.-Nr.: 2880211
 *  @brief   delta: The two bytes following the escape 
             contain unsigned values that indicate horizontal(Y) and vertical(x) offsets
             Bedeutet, dass hier die nächsten 2 Bytes gelesen werden, gecastet, 
             und dann per displayGoTo.x += (cast)horizontal_offset und displayGoTo.y += (cast)vertical_offset) 
             die Koordinaten von displayGoTo entsprechend angepasst werden.
*   @param  void
*   @retval erstmal void
 ******************************************************************************
 */ 
void draw_pixel_absolute02(void) {
  uint8_t horizontal_offset = nxt_chr();
  displayGoTo.x = displayGoTo.x + horizontal_offset;
  uint8_t vertical_offset = nxt_chr();
  displayGoTo.y = displayGoTo.y + vertical_offset;
}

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
 void draw_pixel(void) {
  uint8_t byte1 = nxt_chr();
  uint8_t byte2 = nxt_chr();
  if (byte1 == 0) {
    draw_pixel_absolute(byte2);
  }
  else {
    draw_pixel_encoded(byte1, byte2);
  }
 }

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
int display_bitmap_per_pixel() {
  match_bitmap_size(info_hdr2.biHeight, info_hdr2.biWidth);
  //for(i = 0; i<Pixeldatenende; i++) {}:
  draw_pixel(); 
    return EOK;
}