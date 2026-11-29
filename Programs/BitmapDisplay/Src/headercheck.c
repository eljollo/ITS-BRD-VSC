/**
 * @file headercheck.h
 * @author Thomas Ramba, Matr.Num.: 2842594
 * @date Nov 2026
 *
 * @brief enthält Implementierungen der in headercheck.h deklarierten
 * Funktionen.
 */

// ========== INCLUDES ==========
#include "BMP_types.h"
#include "errorhandler.h"
#include "headers.h"

// ========== KONSTANTEN ==========
#define BI_PIX_NUM 8

// ========== VARIABLEN ==========
static BITMAPFILEHEADER file_hdr_check;
static BITMAPINFOHEADER info_hdr_check;

// ========== FUNKTIONEN ==========
int check_8_bit_rle_requirements(void) {
   RETURN_ON_ERROR(get_info_hdr(&info_hdr_check));
   CHECK_OR_RETURN(info_hdr_check.biBitCount == BI_PIX_NUM,
                   UNSUPPORTED_FORMAT_ERR);
   CHECK_OR_RETURN(info_hdr_check.biCompression == BI_RLE8,
                   UNSUPPORTED_FORMAT_ERR);
   return EOK;
}

// funktionm zum erhalt des OffSets - muss bfOffBits aus BITMAPFILEHEADER
// extrahieren