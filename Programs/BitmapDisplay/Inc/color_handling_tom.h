/**
 * @file color_handling.h
 * @author Thomas Ramba, Matr.Num.: 2842594
 * @date Nov 2026
 *
 * @brief übernimmt auslesen und ablegen der originalen Palette sowie füllen der
 * internen Palette mit vorangegangener Konvertierung der Farben.
 */

#ifndef _COLOR_HANDLING_H
#define _COLOR_HANDLING_H

// ========== INCLUDES ==========
#include <stdint.h>

#define MAX_PALETTE_SIZE 256
extern uint16_t palette[MAX_PALETTE_SIZE];
extern uint32_t palette_size;

/**
 ******************************************************************************
 * @author  Thomas Ramba, Matr.Num.: 2842594
 * @brief   liest originalpalette und legt diese im Speicher ab, füllt parallel
 * interne Palette mit für das LCD Display auf 16-Bit konvertierten Farbwerten.
 * @return  liefert fehlerwert genutzter Hilfsfunktionen bzw. EOK bei Erfolg.
 ******************************************************************************
 */
// int get_palette_size(uint32_t *palette_size);

/**
 ******************************************************************************
 * @author  Thomas Ramba, Matr.Num.: 2842594
 * @brief   liest originalpalette und legt diese im Speicher ab, füllt parallel
 * interne Palette mit für das LCD Display auf 16-Bit konvertierten Farbwerten.
 * @return  liefert fehlerwert genutzter Hilfsfunktionen bzw. EOK bei Erfolg.
 ******************************************************************************
 */
int read_convert_save_palette(void);

#endif