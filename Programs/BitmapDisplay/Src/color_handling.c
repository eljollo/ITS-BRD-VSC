/**
 ******************************************************************************
 * @file    color_handling.c
 * @author  Thomas Ramba, Matr.Num.: 2842594
 * @date    Dez 2026
 *
 * @brief   enthält Implementierungen der in color_handling.h deklarierten
 * Funktionen.
 ******************************************************************************
 */

// ========== INCLUDES ==========
#include "color_handling.h"
#include "BMP_types.h"
#include "errorhandler.h"
#include "headers.h"
#include "input.h"
#include <stdint.h>

// ========== KONSTANTEN ==========
#define RIGHT_SHIFT_RED_N_BLUE 3
#define RIGHT_SHIFT_GREEN 2
#define LEFT_SHIFT_RED 11
#define LEFT_SHIFT_GREEN 5

// ========== VARIABLEN ==========
// INTERNE FARBPALETTE (INT ARRAY)
uint16_t palette[MAX_PALETTE_SIZE];
static RGBQUAD palette_orig[MAX_PALETTE_SIZE];
uint32_t palette_size;
static BITMAPINFOHEADER info_hdr_palette;

// ========== FUNKTIONEN ==========
// HILFSFUNKTION FÜR PALETTENGRÖSSE (biClrUsed)
/**
 ******************************************************************************
 * @author  Thomas Ramba, Matr.Num.: 2842594
 * @brief   liest aus der biClrUsed des INFOHEADERs die Größe der Palette
 * (Anzahl der genuitzten color-Indexe) und speichert diese an der adresse der
 * Variable palette_size.
 * @param   palette_size - Adresse der Variable palette_size.
 * @return  liefert fehlerwert genutzter Hilfsfunktionen bzw. EOK bei Erfolg.
 ******************************************************************************
 */
static int get_palette_size(uint32_t *palette_size) {
   RETURN_ON_ERROR(get_info_hdr(&info_hdr_palette));
   if (info_hdr_palette.biClrUsed == 0) {
      *palette_size = MAX_PALETTE_SIZE;
   } else {
      *palette_size = info_hdr_palette.biClrUsed;
   }
   return EOK;
}

// ORIGINALE PALETTE IN SPEICHER ABLEGEN
/**
 ******************************************************************************
 * @author  Thomas Ramba, Matr.Num.: 2842594
 * @brief   liest via der Funktion read_file (aus input.c) die gesamte
 * Original-Palette ein und legt sie in den Speicher (an die Adresse von
 * palette_orig).
 * @param   palette_orig - Adresse der Original Palette.
 * @return  liefert fehlerwert genutzter Hilfsfunktionen bzw. EOK bei Erfolg.
 ******************************************************************************
 */
static int get_orig_palette(RGBQUAD *palette_orig) {
   RETURN_ON_ERROR(get_palette_size(&palette_size));
   CHECK_OR_RETURN(palette_size == (uint32_t)read_file((char *)palette_orig,
                                                       sizeof(RGBQUAD),
                                                       palette_size),
                   READ_ERR);
   return EOK;
}

// CONVERT ORIGINAL FABRE ZU 16-BIT FARBE
/**
 ******************************************************************************
 * @author  Thomas Ramba, Matr.Num.: 2842594
 * @brief   konvertiert die 8-bit RGB-Farben des RGBQUAD-structs zu einer 16-bit
 * Farbe für das LCD-Display.
 * @param   palette_color - RGBQUAD-struct mit den 3 Farben (und 8-bit reserved,
 * hier aber uninteressant).
 * @return  liefert fehlerwert genutzter Hilfsfunktionen bzw. EOK bei Erfolg.
 ******************************************************************************
 */
static uint16_t convert_color(RGBQUAD palette_color) {
   uint16_t color;
   uint8_t red = palette_color.rgbRed >> RIGHT_SHIFT_RED_N_BLUE;
   uint8_t green = palette_color.rgbGreen >> RIGHT_SHIFT_GREEN;
   uint8_t blue = palette_color.rgbBlue >> RIGHT_SHIFT_RED_N_BLUE;
   return color = red << LEFT_SHIFT_RED | green << LEFT_SHIFT_GREEN | blue;
}

// PALETTE EINLESEN, FARBEN KONVERTIEREN UND IN INTERNER PALETTE ABLEGEN
int read_convert_save_palette(void) {
   RETURN_ON_ERROR(get_orig_palette(palette_orig));
   for (uint32_t i = 0; i < palette_size; i++) {
      uint16_t color = convert_color(palette_orig[i]);
      palette[i] = color;
   }
   return EOK;
}
