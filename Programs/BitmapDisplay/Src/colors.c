/**
 ******************************************************************************
 * @file    colors.c
 * @author  Lasse Bruhn, Matr.-Nr.: 2880211
 * @brief   contains Implementations for Declarations from colors.h
 ******************************************************************************
 */

#include "colors.h"
#include "BMP_types.h"
#include "headercheck.h"
#include "input.h"
#include <stdint.h>
#include <stdbool.h>

uint16_t farbpalette[MAX_COLOR_TABLE_SIZE];

/**
 ******************************************************************************
 *          
 *  @author  Lasse Bruhn, Matr.-Nr.: 2880211
 *  @brief      Nimmt 4 Bytes als RGB-Farbwert an, shiftet um 8 Bit nach rechts zu 24 Bit 
                und konvertiert diesen in 16Bit-RGB-Wert (!liest keine Bytes aus bmp-datei deshalb bytes_to_display)
*   @param  uint32_t color
*   @retval uint16_t color_val
 ******************************************************************************
 */
 uint16_t farbkonvertierung(uint32_t color) {
    uint32_t rgb24 = color >> 8;                 // Reserved, dann Rot, Blau, Grün
    uint8_t red = (uint8_t)((rgb24 >> 16) & 0xFF); // Rot: 5 Byte
    uint8_t green = (uint8_t)((rgb24 >>  8) & 0xFF); // Grün: 6 Byte
    uint8_t blue = (uint8_t)( rgb24        & 0xFF); // Blau: 5 Byte

    return (uint16_t)( ((uint32_t)(red >> 3) << 11) | ((uint32_t)(green >> 2) <<  5)
                     | ((uint32_t)(blue >> 3)) );
 }

  /**
 ******************************************************************************
 *          
 *  @author  Lasse Bruhn, Matr.-Nr.: 2880211
 *  @brief      liest 4 Bytes aus Palettenbereich der BMP-Datei, ruft mit diesem Wert farbkonvertierung(uint32_t color) auf,
                und gibt den ermittelten 16Bit-Farbwert zurück
*   @param  uint32_t color (eher was anderes, void wahrscheinlich)
*   @retval uint16_t color_val
 ******************************************************************************
 */
 uint16_t bytes_to_convert() {
    //byte-offset von dateistart bis pixelbereich ? wird durch nxt_chr()-Implementierung gesolved(ggf. hier ermitteln)
    uint32_t bytes_read = 0;
        for(int i = 0; i < 4; i++) {
            uint8_t current_byte = nxt_chr();
            bytes_read = bytes_read << 8;                        //verschiebt aktuell gesetzten Wert um 1 Byte
            bytes_read = bytes_read | current_byte; //schreibt gelesenes byte an niedrigstwertigstes byte von bytes_read
        }
        return farbkonvertierung(bytes_read);
 }

  /**
 ******************************************************************************
 *          
 *  @author  Lasse Bruhn, Matr.-Nr.: 2880211
 *  @brief      durchläuft Bytes im Palettenbereich der BMP-Datei und ruft dabei
                 (abh. von BITMAPINFOHEADER.abc ) bytes_to_display auf 
                 und schreibt Ergebnis in Array Farbpalette[current_index] von [0] - [255]
                (Anm.: MAX_COLOR_TABLE_SIZE evtl. durch farbpalette_size ersetzen)
*   @param  uint32_t color
*   @retval uint16_t color_val
 ****************************************************************************** 
*/
void fill_farbpalette() {
    for (uint32_t i = 0; i < farbpalette_size; i++) {
        uint16_t color_val = bytes_to_convert();
        farbpalette[i] = color_val;
    }
} 