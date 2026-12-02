/**
 * @file headercheck.h
 * @author Thomas Ramba, Matr.Num.: 2842594
 * @date Nov 2026
 *
 * @brief Wertet die aus den Headern (BITMAPFILEHEADER & BITMAPINFOHEADER)
 * benötigten Infromationen aus und speichert benötigte Werte (etwa bfOffBits)
 * in Variablen zwischen.
 */

#ifndef _HEADERCHECK_H
#define _HEADERCHECK_H

// ========== INCLUDES ==========
#include <stdint.h>

/**
 ******************************************************************************
 * @author  Thomas Ramba, Matr.Num.: 2842594
 * @brief   Checkt die notwwendigen Bedingungen für die eingesetzte 8 Bit
 * RLE-Kodierung (biBitCount:8, biCompression:1).
 * @return  Fehlercode (definiert in errorhandler.h) oder bei Erfolg EOK.
 ******************************************************************************
 */
int check_8_bit_rle_requirements(void);

/**
 ******************************************************************************
 * @author  Thomas Ramba, Matr.Num.: 2842594
 * @brief   gibt die Differenz von ende der Palette bis Anfang des Pixelbereichs
 * in Byte.
 * @return  Fehlercode (definiert in errorhandler.h) oder bei Erfolg EOK.
 ******************************************************************************
 */
int get_distance_to_pixels(uint32_t *distance_to_pixels);

#endif