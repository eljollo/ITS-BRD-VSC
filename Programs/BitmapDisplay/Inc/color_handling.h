/**
 * @file color_handling.h
 * @author Thomas Ramba, Matr.Num.: 2842594
 * @date Nov 2026
 *
 * @brief ... .
 */

#ifndef _COLOR_HANDLING_H
#define _COLOR_HANDLING_H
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