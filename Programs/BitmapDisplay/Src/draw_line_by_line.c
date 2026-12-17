/**
 * @file draw_line_by_line.c
 * @author Thomas Ramba, Matr.Num.: 2842594
 * @date Nov 2026
 *
 * @brief enthält Implementierungen der in display_output.h deklarierten
 * Funktionen.
 */

// ========== INCLUDES ==========
#include "LCD_GUI.h"
#include "LCD_general.h"
#include "../Inc/color_handling_tom.h"
#include "../Inc/display_output_tom.h"
#include "../Inc/errorhandler.h"
#include "../Inc/headercheck_tom.h"
#ifndef COMPRESSION_H
#include "../Inc/compression.h"
#endif
#include "../Inc/input.h"
#include <stdint.h>
#include <stdio.h>

// ========== KONSTANTEN ==========
#define START_X 0

// ========== VARIABLEN ==========
static uint32_t distance_to_pixels;
static Coordinate pencil_tip;
static uint16_t bmp_row[LCD_X_MAXPIXEL];
static uint16_t pos_in_bmp_row = START_X;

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

// =====================================
// ========== ZEILE FÜR ZEILE ==========
// =====================================

// HILFSMETHODEN FÜR ESCAPE (erstes Byte==0)
// 0x00 & 0x00 (new line)
static void new_line(void) {
   pos_in_bmp_row = START_X;
   pencil_tip.y--;
   for (int i = 0; i < LCD_X_MAXPIXEL; i++) {
      bmp_row[i] = BLACK;
   }
}

static int draw_line() {
   GUI_WriteLine(pencil_tip, LCD_X_MAXPIXEL, bmp_row);
   new_line();
   return EOK;
}

// 0x00 & 0x02 (delta)
static int delta(void) {
   int first_byte = nxt_chr();
   CHECK_OR_RETURN(first_byte != EOF, READ_ERR);
   int second_byte = nxt_chr();
   CHECK_OR_RETURN(second_byte != EOF, READ_ERR);

   for (int i = 0; i < first_byte; i++) {
      if (pos_in_bmp_row < LCD_WIDTH) {
         bmp_row[pos_in_bmp_row + i] = BLACK;
         pos_in_bmp_row++;
      }
   }
   int tmp_pencil_tip_x = pos_in_bmp_row;
   if (second_byte > 0x00) {
      draw_line();
   }
   for (int i = 1; i < second_byte; i++) {
      new_line();
   }
   pos_in_bmp_row = tmp_pencil_tip_x;
   return EOK;
}

static int fill_bmp_row(bool *bm_finished) {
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
         if (pos_in_bmp_row < LCD_WIDTH && pencil_tip.y < LCD_HEIGHT) {
            bmp_row[pos_in_bmp_row] = palette[second_byte];
         }
         pos_in_bmp_row++;
      }
   }
   if (first_byte == 0x00 && second_byte == 0x00) {
      draw_line();
   }
   if (first_byte == 0x00 && second_byte == 0x01) {
      draw_line();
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
         if (pos_in_bmp_row < LCD_WIDTH && pencil_tip.y < LCD_HEIGHT) {
            bmp_row[pos_in_bmp_row] = palette[absolute_byte];
         }
         pos_in_bmp_row++;
      }
      if (second_byte % 2 != 0) {
         CHECK_OR_RETURN((nxt_chr() != EOF), READ_ERR);
      }
   }
   return EOK;
}

 /**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.Num.: 2880211
 * @brief   aufrufen, wenn bitmap komprimiert werden muss.
 * @param void
 * @retval EOK bei erfolgreichem durchlauf sonst error-Constant
 ******************************************************************************
 */
static int fill_bmp_row_compressed(bool *bm_finished, bool *row_available) {
    uint8_t rows_filled;
    RETURN_ON_ERROR(fill_five_guys(bm_finished, &rows_filled));
    *row_available = rows_filled > 0;
    if (!*row_available) {
        return EOK;
      } 
    //grenz-index, ab der mit hintergrundfarbe befüllt wird berechnen 
    uint16_t output_width = compression_output_width();
    for (uint16_t i = 0; i < output_width; i++) {
        bmp_row[i] = palette[compress_pixels_to_color()];
      }
    for (uint16_t i = output_width; i < LCD_X_MAXPIXEL; i++) {
        bmp_row[i] = BLACK;
      }
    return EOK;
}

// BITMAP AUF DISPLAY DARSTELLEN

int draw_on_display(int status) {
   //für den fall dass komprimiert werden muss:
   if (status == COMP_CASE) {
      init_pencil();
      bool bm_finished = false;
      while (!bm_finished) {
         bool row_available = false;
         RETURN_ON_ERROR(fill_bmp_row_compressed(&bm_finished, &row_available));
         if (row_available) {
            draw_line();
         }
      }
      return EOK;
   }
   //bitmap muss nicht komprimiert werden:
   init_pencil();
   bool bm_finished = false;
   while (!bm_finished) {
      RETURN_ON_ERROR(fill_bmp_row(&bm_finished));
      }
   return EOK;
}