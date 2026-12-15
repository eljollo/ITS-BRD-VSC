/**
 ******************************************************************************
 * @file header_handling.c
 * @author Thomas Ramba, Matr.Num.: 2842594
 * @date Dez 2026
 *
 * @brief enthält Implementierungen der in headercheck.h deklarierten
 * Funktionen.
 ******************************************************************************
 */

// ========== INCLUDES ==========
#include "BMP_types.h"
#include "color_handling.h"
#include "errorhandler.h"
#include "headers.h"
#include <stdint.h>

// ========== KONSTANTEN ==========
#define BI_PIX_NUM 8

// ========== VARIABLEN ==========
static BITMAPFILEHEADER file_hdr_check;
static BITMAPINFOHEADER info_hdr_check;
static uint32_t offbits;

// ========== FUNKTIONEN ==========
// CHECK VON 8 BIT RLE KODIERUNGSANFORDERUNGEN
int check_8_bit_rle_requirements(void) {
   RETURN_ON_ERROR(get_info_hdr(&info_hdr_check));
   CHECK_OR_RETURN(info_hdr_check.biBitCount == BI_PIX_NUM,
                   UNSUPPORTED_FORMAT_ERR);
   CHECK_OR_RETURN(info_hdr_check.biCompression == BI_RLE8,
                   UNSUPPORTED_FORMAT_ERR);
   return EOK;
}

// SPEICHERT WERT VON BFOFFBITS (bfOffBits aus BITMAPFILEHEADER)
/**
 ******************************************************************************
 * @author  Thomas Ramba, Matr.Num.: 2842594
 * @brief   holt sich bfOffBits (Offset von Anfang FILEHEADER bis bitmap bits)
 * aus FILEHEADER und speichert diese in offbits.
 * @param   offbits - Adresse für bfOffBits-Wert.
 * @return  liefert fehlerwert genutzter Hilfsfunktionen bzw. EOK bei Erfolg.
 ******************************************************************************
 */
static int get_bfoffbits(uint32_t *offbits) {
   RETURN_ON_ERROR(get_file_hdr(&file_hdr_check));
   *offbits = file_hdr_check.bfOffBits;
   return EOK;
}

// BESTIMMT "FEHLENDE" DISTANZ VON ENDE HEADER BIS ANFANG PIXELBEREICH
int get_distance_to_pixels(uint32_t *distance_to_pixels) {
   RETURN_ON_ERROR(get_bfoffbits(&offbits));
   uint32_t header_and_palette_size =
       (sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) +
        (palette_size * sizeof(RGBQUAD)));
   CHECK_OR_RETURN(offbits >= header_and_palette_size, FORMAT_ERR);
   *distance_to_pixels = offbits - header_and_palette_size;
   return EOK;
}
