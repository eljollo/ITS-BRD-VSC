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
/**
 ******************************************************************************
 * @author  Thomas Ramba, Matr.Num.: 2842594
 * @brief   initialisiert den "Stift" also die x- und y-Koordinate für die draw
 * Funktionen.
 ******************************************************************************
 */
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
/**
 ******************************************************************************
 * @author  Thomas Ramba, Matr.Num.: 2842594
 * @brief   führt Zeilenumbruch aus (x-Position in bmp_row wird auf Anfang
 * zurückgesetzt, y-Koordinate dekrementiert und bmp_row-Array auf
 * Hintergrundfarbe gesetzt).
 ******************************************************************************
 */
static void new_line(void) {
   pos_in_bmp_row = START_X;
   pencil_tip.y--;
   for (int i = 0; i < LCD_X_MAXPIXEL; i++) {
      bmp_row[i] = BLACK;
   }
}

/**
 ******************************************************************************
 * @author  Thomas Ramba, Matr.Num.: 2842594
 * @brief   zeichnet eine Pixel-Zeile (aka Linie) auf das Display gefolgt von
 * einem Zeilenumbruch.
 * @return  liefert fehlerwert genutzter Hilfsfunktionen bzw. EOK bei Erfolg.
 ******************************************************************************
 */
static int draw_line() {
   GUI_WriteLine(pencil_tip, LCD_X_MAXPIXEL, bmp_row);
   new_line();
   return EOK;
}

// 0x00 & 0x02 (delta)
/**
 ******************************************************************************
 * @author  Thomas Ramba, Matr.Num.: 2842594
 * @brief   Hilfsfunktion um das "Delta" (1. Byte: 0x00; 2. Byte: 0x02)
 * umzusetzen. Die zwei Folgebytes (x- und y-Offset) werden gelesen und abhängig
 * von den Offsets entsprechende Operationen vorgenommen (x- und y-
 * entsprechend vorsetzen bzw. falls notwendig Zeilenumbrüche ausführen).
 * @return  liefert fehlerwert genutzter Hilfsfunktionen bzw. EOK bei Erfolg.
 ******************************************************************************
 */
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
// ENCODED MODUS HILFSFUNKTION
/**
 ******************************************************************************
 * @author  Thomas Ramba, Matr.Num.: 2842594
 * @brief   führt "ecoded drawing" aus. ausgehend vom 1. Byte wird entsprechende
 * Anzahl an Pixeln mit Farbreferenz des zweiten Byte gefüllt.
 * @param   first_byte - erstes gelesenes Byte.
 * @param   second_byte - zweites gelesenes Byte.
 * @return  liefert fehlerwert genutzter Hilfsfunktionen bzw. EOK bei Erfolg.
 ******************************************************************************
 */
static int encoded_drawing(int first_byte, int second_byte) {
   CHECK_OR_RETURN((uint32_t)second_byte < palette_size, COL_TAB_ERR);
   for (int i = 0; i < first_byte; i++) {
      if (pos_in_bmp_row < LCD_WIDTH && pencil_tip.y < LCD_HEIGHT) {
         bmp_row[pos_in_bmp_row] = palette[second_byte];
      }
      pos_in_bmp_row++;
   }
   return EOK;
}

// ABSOLUT MODUS HILFSFUNKTION
/**
 ******************************************************************************
 * @author  Thomas Ramba, Matr.Num.: 2842594
 * @brief   fürht "absolute drawing" aus. abhängig vom zweiten gelesenen Byte
 * sind die folgenden Bytes als einzelne Farbcodes definiert und werden
 * entsprechend in das bmp_row array geschrieben.
 * @param   second_byte - zweites Byte wird übergeben.
 * @return  liefert fehlerwert genutzter Hilfsfunktionen bzw. EOK bei Erfolg.
 ******************************************************************************
 */
static int absolute_drawing(int second_byte) {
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
   return EOK;
}

// SWITCH CASE OUTSOURCED (wegen zu hoher kognitiver Komplexität)
/**
 ******************************************************************************
 * @author  Thomas Ramba, Matr.Num.: 2842594
 * @brief   führt ein switch-case aus, in dem unterschieden wird welche Aktion
 * den eingelesenen zwei Byte zu folgen hat und ruft entsprechende Funktion(en)
 * auf.
 * @param   first_byte - erstes gelesenes Byte.
 * @param   bm_finished - bool ob bild bereits vollst. dargestellt.
 * @param   second_byte - zweites gelesenes Byte.
 * @return  liefert fehlerwert genutzter Hilfsfunktionen bzw. EOK bei Erfolg.
 ******************************************************************************
 */
static int switch_case_outsourced(int first_byte, bool *bm_finished,
                                  int second_byte) {
   switch (first_byte) {
   case 0x00:
      switch (second_byte) {
      case 0x00: // ESCAPE: END OF LINE
         draw_line();
         break;
      case 0x01: // ESCAPE: END OF BITMAP
         draw_line();
         *bm_finished = true;
         return EOK;
         break;
      case 0x02: // DELTA
         RETURN_ON_ERROR(delta());
         break;
      default: // ABSOLUT MODUS (0x03 bis 0xFF)
         RETURN_ON_ERROR(absolute_drawing(second_byte));
         break;
      }
   default: // ENCODED MODE & ERSTES BYTE > 0x00
      RETURN_ON_ERROR(encoded_drawing(first_byte, second_byte));
      break;
   }
   return EOK;
}

// FILL BMP ROW
/**
 ******************************************************************************
 * @author  Thomas Ramba, Matr.Num.: 2842594
 * @brief   liest zwei Byte, bestimmt ob Bild zuende ist und ruft dann
 * switch_case_outsourced auf um auf eingelesene Bytes zu reagieren.
 * @param   bm_finished - bool ob bild bereits vollst. dargestellt.
 * @return  liefert fehlerwert genutzter Hilfsfunktionen bzw. EOK bei Erfolg.
 ******************************************************************************
 */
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

   RETURN_ON_ERROR(
       switch_case_outsourced(first_byte, bm_finished, second_byte));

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
      init_pencil(); //am anfang unabh. von fall aufrufen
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
