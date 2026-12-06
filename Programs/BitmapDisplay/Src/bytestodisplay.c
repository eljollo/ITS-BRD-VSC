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
 #include "errorhandler.h"
#include "headercheck.h"
#include "input.h"
#include "colors.h"
#include "bytesToDisplay.h"
#include <stdint.h>
#include <stdio.h>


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
*   @retval errorhandling-Constant
 ******************************************************************************
 */
int match_bitmap_size(LONG bi_height, LONG bi_width) {
  if (check_bitmap_size(bi_height, bi_width) != true) {
    //bild verkleinern, d.h. komprimieren, oder nicht darstellbaren Teil abschneiden(in teilaufgabe a))
    info_hdr2.biWidth = LCD_X_MAXPIXEL;
    info_hdr2.biHeight = LCD_Y_MAXPIXEL;
  }
  return EOK;
}

 /**
 ******************************************************************************
 *          
 *  @author  Lasse Bruhn, Matr.-Nr.: 2880211
 *  @brief   Nimmt (für GUI_drawPoint valide) xy-Koordinaten entgegen und zeichnet 
             an diese einen Pixel in der Farbe, welche in der Farbpalette am übergebenen Index liegt.
             Wird von restlichen draw-Funktionen zum Pixelzeichnen/Punktezeichnen benutzt, sofern nötig.
*   @param  uint32_t x, uint32_t y, uint8_t color_index
*   @retval void, da diese Funktion nur aufgerufen wird, wenn übergebene xy-Koordinate
            valide ist(VALID_COORDINATE-Macro)
 ******************************************************************************
 */
static void draw_pixel_if_visible(uint32_t x, uint32_t y, uint8_t color_index) {
  if ((x < LCD_WIDTH) && (y < LCD_HEIGHT)) {
    Coordinate pixel = {
      .x = (POINT)x,
      .y = (POINT)y
    };
    GUI_drawPoint(pixel, farbpalette[color_index], DOT_PIXEL_1X1, DOT_FILL_AROUND);
  }
}

 /**
 ******************************************************************************
 *          
 *  @author  Lasse Bruhn, Matr.-Nr.: 2880211
 *  @brief      wird von draw_pixel() aufgerufen, wenn 1. gelesenes Byte nicht 0 ist.
                zeichnet anzahl der in byte1 angegebenen Pixel hintereinander(in zeile) in Farbe farbpalette[byte2] auf Display
*   @param  uint8_t byte1, uint8_t byte2
*   @retval erstmal void,
 ******************************************************************************
 */

int draw_pixel_encoded(uint8_t byte1, uint8_t byte2) {
  uint32_t start_x = display_go_to.x;
  uint32_t row_y = display_go_to.y;
  uint32_t next_x = start_x + byte1;
  CHECK_OR_RETURN(next_x <= UINT16_MAX, FORMAT_ERR);

  for (uint32_t i = 0; i < byte1; i++) {
    draw_pixel_if_visible(start_x + i, row_y, byte2);
  }

  display_go_to.x = (POINT)next_x;
  return EOK;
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
 int draw_pixel_absolute(uint8_t byte2) {
  switch (byte2) {
    case 0:
    return draw_pixel_absolute00();
    break;
    case 1:
    return draw_pixel_absolute01();
    break;
    case 2:
    return draw_pixel_absolute02();
    break;
    default:
    {
      uint32_t start_x = display_go_to.x;
      uint32_t row_y = display_go_to.y;
      uint32_t next_x = start_x + byte2;
      CHECK_OR_RETURN(next_x <= UINT16_MAX, FORMAT_ERR);

      for (uint32_t i = 0; i < byte2; i++) {
        int read_byte = nxt_chr();
        CHECK_OR_RETURN(EOF != read_byte, READ_ERR);
        draw_pixel_if_visible(start_x + i, row_y, (uint8_t)read_byte);
      }

      if (0 != (byte2 & 1u)) {
        CHECK_OR_RETURN(EOF != nxt_chr(), READ_ERR);
      }

      display_go_to.x = (POINT)next_x;
      return EOK;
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
int draw_pixel_absolute00(void) {
  display_go_to.x = 0;
  if (0 == display_go_to.y) {
    display_go_to.y = LCD_HEIGHT;
  }
  else if (display_go_to.y < LCD_HEIGHT) {
    display_go_to.y--;
  }
  return EOK;
}  
//end of Bitmap (returns EOK and finishes display_bitmap_per_pixel()-Execution via the return-Statement)
//return kommt vermutlich eher in drawPixel() 
int draw_pixel_absolute01(void) {
  return EOF;
}  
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
int draw_pixel_absolute02(void) {
  int horizontal_byte = nxt_chr();
  CHECK_OR_RETURN(EOF != horizontal_byte, READ_ERR);
  int vertical_byte = nxt_chr();
  CHECK_OR_RETURN(EOF != vertical_byte, READ_ERR);

  uint32_t next_x = (uint32_t)display_go_to.x + (uint8_t)horizontal_byte;
  int32_t next_y = (int32_t)display_go_to.y - (uint8_t)vertical_byte;
  //overflow-check vor Casting auf POINT:
  CHECK_OR_RETURN((next_x <= UINT16_MAX) && (next_y >= 0) && (next_y <= UINT16_MAX), FORMAT_ERR);

  display_go_to.x = (POINT)next_x;
  display_go_to.y = (POINT)next_y;
  return EOK;
}

 /**
 ******************************************************************************
 *          
 *  @author  Lasse Bruhn, Matr.-Nr.: 2880211
 *  @brief  Durchläuft Pixelbereich der BMP-Datei 
            liest per nxt_chr() zwei Bytes ein, castet diese jew. zu uint8_t und ruft, je nachdem wie diese sind, 
            entsprechend draw_pixel_encoded(uint8_t byte1, uint8_t byte2) oder draw_pixel_absolute(uint8_t byte2)
*   @param  void
*   @retval erstmal void
 ******************************************************************************
 */ 
 int draw_pixel(void) {
  int first_byte = nxt_chr();
  CHECK_OR_RETURN(EOF != first_byte, READ_ERR);
  int second_byte = nxt_chr();
  CHECK_OR_RETURN(EOF != second_byte, READ_ERR);

  uint8_t byte1 = (uint8_t)first_byte;
  uint8_t byte2 = (uint8_t)second_byte;
  if (byte1 == 0) {
    return draw_pixel_absolute(byte2);
  }
  //else:
  return draw_pixel_encoded(byte1, byte2);
  
 }

 /**
 ******************************************************************************
 *          
 *  @author  Lasse Bruhn, Matr.-Nr.: 2880211
 *  @brief  wird nach der Farbkonvertierung aufgerufen. 
            Sorgt bei aufruf in main dafür, dass display_bitmap_per_pixel erst aufgerufen wird, wenn nxt_chr()
            am Pixelbereich angelangt ist.
            Überbrückt/durchläuft Bytes, die zwischen Palettenende und Pixelbereich liegen  
*   @retval int errorhandling-Constants
 ******************************************************************************
*/
int travel_distance_to_pixelstart(void) {
   //RETURN_ON_ERROR(get_distance_to_pixels(&distance_to_pixels));
   if (distance_to_pixels > 0) {
      for (uint32_t i = 0; i < distance_to_pixels; i++) {
         CHECK_OR_RETURN(nxt_chr() != EOF, READ_ERR);
      }
   }
   return EOK;
}


/**
 ******************************************************************************
 *          
 *  @author  Lasse Bruhn, Matr.-Nr.: 2880211
 *  @brief  Gibt aktuell verarbeitetes Bild (pixelweise) auf LCD-Display aus.
            Ruft dafür die obigen Funktionen auf, bzw. draw_pixel() solange auf, bis der return-Wert EOF (oder Fehlerkonstante) ist.
            Arbeitet korrekt, wenn vorher travel_distance_to_pixelstart() aufgerufen wurde.
*   @param  void
*   @retval int draw_pixel_retval
 ******************************************************************************
 */ 
int display_bitmap_per_pixel() {
  //height-check evtl. nicht benötigt
  uint32_t visible_height = (uint32_t)info_hdr2.biHeight;
  if (visible_height > LCD_HEIGHT) {
    visible_height = LCD_HEIGHT;
  }
  CHECK_OR_RETURN(visible_height > 0, HEADER_ERR);
  RETURN_ON_ERROR(match_bitmap_size(info_hdr2.biHeight, info_hdr2.biWidth));

  //sorgt für startpunkt der Darstellung auf Display unten links
  display_go_to.x = 0;
  display_go_to.y = (POINT)(visible_height - 1);
  int draw_pixel_retval = EOK;
  while (draw_pixel_retval != EOF){
    draw_pixel_retval = draw_pixel();
    if ((EOK != draw_pixel_retval) && (EOF != draw_pixel_retval)) {
      return draw_pixel_retval;
    }
  }
  return draw_pixel_retval;
}