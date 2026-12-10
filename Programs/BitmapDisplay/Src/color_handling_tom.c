/**
 ******************************************************************************
 * @file    color_handling.c
 * @author  Thomas Ramba, Matr.Num.: 2842594
 * @date    Nov 2026
 *
 * @brief   enthält Implementierungen der in color_handling.h deklarierten
 * Funktionen.
 ******************************************************************************
 */
// ========== INCLUDES ==========
#include "../inc/color_handling_tom.h"
#include "../inc/BMP_types.h"
#include "../inc/errorhandler.h"
#include "../inc/headers.h"
#include "../inc/input.h"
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
int get_palette_size(uint32_t *palette_size) {
   RETURN_ON_ERROR(get_info_hdr(&info_hdr_palette));
   if (info_hdr_palette.biClrUsed == 0) {
      *palette_size = MAX_PALETTE_SIZE;
   } else {
      *palette_size = info_hdr_palette.biClrUsed;
   }
   return EOK;
}

// ORIGINALE PALETTE IN SPEICHER ABLEGEN
static int get_orig_palette(RGBQUAD *palette_orig) {
   RETURN_ON_ERROR(get_palette_size(&palette_size));
   CHECK_OR_RETURN(palette_size == (uint32_t)read_file((char *)palette_orig,
                                                       sizeof(RGBQUAD),
                                                       palette_size),
                   READ_ERR);
   return EOK;
}

// CONVERT ORIGINAL FABRE ZU 16-BIT FARBE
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

// ========== AUFBAU / STRUKTUR ==========
// BITMAPFILEHEADER
// bfType       - Filetype - muss BM (0x4d42) sein
// bfSize       - bitmap größe - in bytes
// bfReserved1  - reserviert - muss Null sein
// bfReserved2  - reserviert - muss Null sein
// bfOffBits    - OFFSET (in bytes) von Anfang BITMAPFILEHEADER bis struktur
// der bitmap

// BITMAPINFOHEADER
// biSize
// biWidth
// biHeight
// biPlanes
// biBitCount       - anzahl bits-per-pixel - für unsere kodierung müsste
// das 24 sein (also 3-Byte Triplet pro Farbe) biCompression    - BI_RLE8
// (=1)  - Voraussetzung für die RLE Kodierung biSizeImage biXPelsPerMeter
// biYPelsPerMeter
// biClrUsed
// biClrImportant

// ========== TO DO ==========
// GUI_drqwPoint auf Farbe die gegeben wird verweisen Check bei Abruf der
// Farbe, ob diese auch in der Palette existiert (bspw keine Farbe wo die
// zweite Zahl außerhalb der palette liegt)
