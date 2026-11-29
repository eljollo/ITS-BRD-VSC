/**
 * @file display_output.c
 * @author Thomas Ramba, Matr.Num.: 2842594
 * @date Nov 2026
 *
 * @brief enthält Implementierungen der in display_output.h deklarierten
 * Funktionen.
 */

// ========== INCLUDES ==========
#include "LCD_GUI.h"
#include "LCD_general.h"
#include "color_handling.h"
#include "errorhandler.h"
#include "headercheck.h"
#include "input.h"
#include <stdint.h>

// ========== KONSTANTEN ==========
#define START_X_Y 0

// ========== VARIABLEN ==========
static uint32_t distance_to_pixels;
static Coordinate pencil_tip;

// ========== FUNKTIONEN ==========
// KOORDINATEN INITIIEREN (x=0, y=0)
void init_pencil(void) {
   pencil_tip.x = START_X_Y;
   pencil_tip.y = START_X_Y;
}

// AN DEN START DES PIXEL BEREICHS GEHEN
int travel_distance_to_pixelstart(void) {
   RETURN_ON_ERROR(get_distance_to_pixels(&distance_to_pixels));
   if (distance_to_pixels > 0) {
      for (uint32_t i = 0; i < distance_to_pixels; i++) {
         nxt_chr();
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
   pencil_tip.x = START_X_Y;
   pencil_tip.y++;
}

// 0x00 & 0x02 (delta)
static void delta(void) {
   int first_byte = nxt_chr();
   int second_byte = nxt_chr();
   pencil_tip.x += first_byte;
   pencil_tip.y += second_byte;
}

// BITMAP AUF DISPLAY DARSTELLEN
int draw_on_display() {
   int first_byte = nxt_chr();
   int second_byte = nxt_chr();
   if (first_byte > 0x00) {
      CHECK_OR_RETURN((uint32_t)second_byte <= palette_size, COL_TAB_ERR);
      for (int i = 0; i < first_byte; i++) {
         GUI_drawPoint(pencil_tip, palette[second_byte], DOT_PIXEL_1X1,
                       DOT_FILL_AROUND);
         pencil_tip.x++;
      }
   }
   if (first_byte == 0x00 && second_byte == 0x00) {
      new_line();
   }
   if (first_byte == 0x00 && second_byte == 0x01) {
      return EOK;
   }
   if (first_byte == 0x00 && second_byte == 0x02) {
      delta();
   }
}
