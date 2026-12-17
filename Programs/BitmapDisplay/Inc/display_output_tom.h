/**
 * ******************************************************************************
 * @file draw_on_display.h
 * @author Thomas Ramba, Matr.Num.: 2842594
 * @date Dez 2026
 *
 * @brief Enthält funktionen für die Displayausgabe von BMP Bildern.
 ******************************************************************************
 */


#ifndef _DISPLAY_OUTPUT_H
#define _DISPLAY_OUTPUT_H

/**
 ******************************************************************************
 * @author  Thomas Ramba, Matr.Num.: 2842594
 * @brief   Verbraucht Bytes die sich zwischen dem Ende der Palette und dem
 * Start des Pixelbereichs befinden.
 * @return  Fehlercode (definiert in errorhandler.h) oder bei Erfolg EOK..
 ******************************************************************************
 */
int travel_distance_to_pixelstart(void);

/**
 ******************************************************************************
 * @author  Thomas Ramba, Matr.Num.: 2842594
 * @brief   nutzt abhängig vom hinterlegten .c file (draw_line_by_line.c bzw
 * draw_pixel_by_pixel.c) die entsprechende funktion um das Bild auf dem Display
 * darzustellen.
 * @return  Fehlercode (definiert in errorhandler.h) oder bei Erfolg EOK..
 ******************************************************************************
 */
int draw_on_display(int status);

#endif