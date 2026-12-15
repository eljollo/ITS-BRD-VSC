/**
 * @file display_output.c
 * @author Thomas Ramba, Matr.Num.: 2842594
 * @date Nov 2026
 *
 * @brief enthält Implementierungen der in display_output.h deklarierten
 * Funktionen sowie weiterer intern verwendeter Hilfsfunktionen.
 */

// ========== INCLUDES ==========
#include "display_output_tom.h"
#include "LCD_GUI.h"
#include "LCD_general.h"
#include "color_handling_tom.h"
#include "errorhandler.h"
#include "headercheck_tom.h"
#include "input.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

// ========== KONSTANTEN ==========
#define START_X 0

// ========== VARIABLEN ==========
static uint32_t distance_to_pixels;
static Coordinate pencil_tip;

// ========== FUNKTIONEN ==========
// KOORDINATEN INITIIEREN (x=0, y=320)
static void init_pencil(void) {
   pencil_tip.x = START_X;
   pencil_tip.y = LCD_Y_MAXPIXEL - 1;
}

// AN DEN START DES PIXEL BEREICHS GEHEN
int travel_distance_to_pixelstart(void) {
   RETURN_ON_ERROR(get_distance_to_pixels(&distance_to_pixels));
   if (distance_to_pixels > 0) {
      for (uint32_t i = 0; i < distance_to_pixels; i++) {
         CHECK_OR_RETURN(nxt_chr() != EOF, READ_ERR);
      }
   }
   return EOK;
}

// NORMAL DRAWING (encoded mode)
// - erstes Byte gibt Anzahl an Pixeln an, zweites Byte den Farbcode

// ESCAPE (encoded mode)
// - erstes Byte 0 und zweites Byte 0, 1 oder 2
// - zweites Byte == 0 : end of line
// - zweites Byte == 1 : end of bitmap
// - zweites Byte == 2 : nächste 2 Bytes: unsigned value horizontal & vertical
// offset
// --> einfluss auf coordinaten

// HILFSMETHODEN FÜR ESCAPE (erstes Byte==0)
// 0x00 & 0x00 (new line)
static void new_line(void) {
   pencil_tip.x = START_X;
   pencil_tip.y--;
}

// 0x00 & 0x02 (delta)
static int delta(void) {
   int first_byte = nxt_chr();
   CHECK_OR_RETURN(first_byte != EOF, READ_ERR);

   int second_byte = nxt_chr();
   CHECK_OR_RETURN(second_byte != EOF, READ_ERR);
   pencil_tip.x += first_byte;
   pencil_tip.y -= second_byte;
   return EOK;
}

// =====================================
// ========== PIXEL FÜR PIXEL ==========
// =====================================
// BITMAP EINLESEN UND PIXEL MALEN
static int draw_pixel(bool *bm_finished) {
   int first_byte = nxt_chr();
   CHECK_OR_RETURN(first_byte != EOF, READ_ERR);
   int second_byte = nxt_chr();
   CHECK_OR_RETURN(second_byte != EOF, READ_ERR);

   *bm_finished = false;

   if (pencil_tip.y > LCD_HEIGHT) {
      *bm_finished = true;
      return EOK;
   }
   if (first_byte > 0x00) {
      CHECK_OR_RETURN((uint32_t)second_byte < palette_size, COL_TAB_ERR);
      for (int i = 0; i < first_byte; i++) {
         if (pencil_tip.x < LCD_WIDTH && pencil_tip.y < LCD_HEIGHT) {
            GUI_drawPoint(pencil_tip, palette[second_byte], DOT_PIXEL_1X1,
                          DOT_FILL_AROUND);
         }
         pencil_tip.x++;
      }
   }
   if (first_byte == 0x00 && second_byte == 0x00) {
      new_line();
   }
   if (first_byte == 0x00 && second_byte == 0x01) {
      *bm_finished = true;
      return EOK;
   }
   if (first_byte == 0x00 && second_byte == 0x02) {
      RETURN_ON_ERROR(delta());
   }
   if (first_byte == 0x00 && second_byte > 0x02) { // ABSOLUTE MODUS
      for (int i = 0; i < second_byte; i++) {
         int absolute_byte = nxt_chr();
         CHECK_OR_RETURN(absolute_byte != EOF, READ_ERR);
         CHECK_OR_RETURN((uint32_t)absolute_byte < palette_size, COL_TAB_ERR);
         if (pencil_tip.x < LCD_WIDTH && pencil_tip.y < LCD_HEIGHT) {
            GUI_drawPoint(pencil_tip, palette[absolute_byte], DOT_PIXEL_1X1,
                          DOT_FILL_AROUND);
         }
         pencil_tip.x++;
      }
      if (second_byte % 2 != 0) {
         CHECK_OR_RETURN((nxt_chr() != EOF), READ_ERR);
      }
   }
   return EOK;
}

// BITMAP AUF DISPLAY DARSTELLEN
int draw_on_display(void) {
   init_pencil();
   bool bm_finished = false;
   while (!bm_finished) {
      RETURN_ON_ERROR(draw_pixel(&bm_finished));
   }
   return EOK;
}
