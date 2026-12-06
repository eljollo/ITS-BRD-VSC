
#include "BMP_types.h"
#include "MS_basetypes.h"
#include "errorhandler.h"
#include "headers.h"
#include <headercheck.h>
#include <stdint.h>

BITMAPINFOHEADER info_hdr2;
BITMAPFILEHEADER file_hdr;
uint32_t offbits;
uint32_t farbpalette_size;
uint32_t distance_to_pixels;

/**
 ******************************************************************************
 * @file    headercheck.h
 * @author  Lasse Bruhn, Matr.-Nr.: 2880211, Thomas Ramba Matr.nr.:
 * @brief   prüft anhand der ausgelesenen header-Infos, ob biBitCount == 8 und biCompression == 1
            holt Werte in structs file_hdr, info_hdr, holt aus diesen biCompression, biBitCount 
            und vergleicht diese mit Konstanten
 ******************************************************************************
 */

int check_correct_format(BITMAPINFOHEADER *info_hdr) {

    RETURN_ON_ERROR(get_info_hdr(info_hdr)); /* zweiten Header holen */
    CHECK_OR_RETURN(info_hdr->biBitCount==BIBITCOUNT && info_hdr->biCompression==BICOMPRESSION, UNSUPPORTED_FORMAT_ERR);
    return EOK;
} 


/**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.-Nr.: 2880211, Thomas Ramba Matr.nr.:
 * @brief   speichert bit-offset 
 * @param speicheradresse für bit-offset
 * @retval errorhandling-Konstante
 ******************************************************************************
 */
int get_bfoffbits(uint32_t *offbits) {
   RETURN_ON_ERROR(get_file_hdr(&file_hdr));
   *offbits = file_hdr.bfOffBits;
   return EOK;
}

/**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.-Nr.: 2880211, Thomas Ramba Matr.nr.:
 * @brief   speichert groeße der farbpalette, bzw. anzahl der (genutzten) Farbeinträge
 * @param   speicheradresse für Wert
 * @retval  errorhandling-Konstante
 ******************************************************************************
 */
 int get_farbpalette_size(uint32_t *farbpalette_size) {
    RETURN_ON_ERROR(get_info_hdr(&info_hdr2));
    *farbpalette_size = info_hdr2.biClrUsed;
    if ((0 == *farbpalette_size) && (info_hdr2.biBitCount <= 8)) {
       *farbpalette_size = 1u << info_hdr2.biBitCount;
    }
    CHECK_OR_RETURN(MAX_COLOR_TABLE_SIZE >= *farbpalette_size, FORMAT_ERR);
    return EOK;
 }

/**
 ******************************************************************************
 * @author  Lasse Bruhn, Matr.-Nr.: 2880211, Thomas Ramba Matr.nr.:
 * @brief   speichert distanz in bytes von Paletten-Ende bis zum start des Pixelbereichs
 * @param   speicheradresse für berechneten Wert
 * @retval  errorhandling-Konstante
 ******************************************************************************
*/
int get_distance_to_pixels(uint32_t *distance_to_pixels) {
   RETURN_ON_ERROR(get_bfoffbits(&offbits));
   uint32_t header_and_palette_size =
       (sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) +
        (farbpalette_size * sizeof(RGBQUAD)));
   CHECK_OR_RETURN(offbits >= header_and_palette_size, FORMAT_ERR);
   *distance_to_pixels = offbits - header_and_palette_size;
   return EOK;
}

