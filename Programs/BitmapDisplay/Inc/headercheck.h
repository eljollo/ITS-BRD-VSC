#ifndef _HEADERCHECK_H
#define _HEADERCHECK_H 

#include "headers.h"
#include <errorhandler.h>
#include <stdint.h>
#include <BMP_types.h>

/**
 ******************************************************************************
 * @file    headercheck.h
 * @author  Lasse Bruhn, Matr.-Nr.: 2880211, Thomas Ramba Matr.nr.:
 * @brief   prüft anhand der ausgelesenen header-Infos, ob biBitCount == 8 und biCompression == 1
            holt Werte in structs file_hdr, info_hdr, holt aus diesen biCompression, biBitCount 
            und vergleicht diese mit Konstanten
 ******************************************************************************
 */

#define BIBITCOUNT 8
#define BICOMPRESSION 1
/*globale Variablen, da verschiedene Module dieselben enthaltenen Werte benötigen
  und ggf. einige davon ändern können/müssen.
  Durch bessere Lösung ersetzen sobald möglich*/
extern BITMAPINFOHEADER info_hdr2;
extern BITMAPFILEHEADER file_hdr;
extern uint32_t offbits;
extern uint32_t farbpalette_size;
extern uint32_t distance_to_pixels;

int check_correct_format(BITMAPINFOHEADER *info_hdr);

/**
 ******************************************************************************
 * @file    headercheck.h
 * @author  Lasse Bruhn, Matr.-Nr.: 2880211, Thomas Ramba Matr.nr.:
 * @brief   
 ******************************************************************************
 */
int get_bfoffbits(uint32_t *offbits);

/**
 ******************************************************************************
 * @file    headercheck.h
 * @author  Lasse Bruhn, Matr.-Nr.: 2880211, Thomas Ramba Matr.nr.:
 * @brief   speichert Größe der Farbpaletten-Sektion(biClrUsed) der aktuell verarbeiteten Bitmap(in Bytes)
 ******************************************************************************
 */
 int get_farbpalette_size(uint32_t *farbpalette_size);

/**
 ******************************************************************************
 * @file    headercheck.h
 * @author  Lasse Bruhn, Matr.-Nr.: 2880211, Thomas Ramba Matr.nr.:
 * @brief   speichert distanz in bytes von palettenende bis zum start des Pixeldatenbereichs
 ******************************************************************************
*/
int get_distance_to_pixels(uint32_t *distance_to_pixels);

#endif