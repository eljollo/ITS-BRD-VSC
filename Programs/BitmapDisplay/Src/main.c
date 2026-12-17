/**
 ******************************************************************************
 * @file    main.c  --  Starthilfe zur BITMAP-Uebung
 * @brief   Rahmenprogramm, das den Studierenden als Starthilfe uebergeben wird.
 *
 *          Diese Version leistet bereits:
 *            1. Transport waehlen (S7/PF7 = USB-CDC, S6/PF6 = UART-via-USB)
 *               und initialisieren: ask_transport() + init_input(); danach
 *               Hilfetext (show_s5_hint()) und Warten auf S5 (PF5), bevor das
 *               erste Bild uebertragen wird
 *            2. BITMAP-Header der naechsten Datei einlesen, pruefen und die
 *               Infos auf dem LCD-Display ausgeben: input_file_header()
 *               aus fileHeader.c
 *            3. danach wird per Tastendruck S5 (PF5) das naechste Bild
 *               angefordert -- das Warten auf S5 passiert in
 *               input_file_header() (wait_for_s_i(5)), ein Tastendruck
 *               (egal wie lange) genuegt; die naechste Schleifeniteration
 *               liest das Bild ueber open_nxt_file() ein
 *
 ******************************************************************************
 */
// #define PIXEL_BY_PIXEL
#ifndef PIXEL_BY_PIXEL
#define LINE_BY_LINE
#include "error.h"
#endif

#include "LCD_GUI.h"
#include "LCD_Touch.h"
#include "../Inc/color_handling_tom.h"
#include "../Inc/display_output_tom.h" // ===== NEW =====
#include "../Inc/errorHandler.h"
#include "../Inc/fileHeader.h"   /* input_file_header */
#include "fontsFLASH.h"
#include "../Inc/headercheck_tom.h" // ===== NEW =====
#include "init.h"
#include "../Inc/input.h" /* ask_transport, init_input */
#include "../Inc/usb_clock_config.h"
#include <timer.h>
#include "../Inc/compression.h"

/**
 * @brief  Main program
 * @param  None
 * @retval None
 */
int main(void) {
   initITSboard();      // Initialisierung des ITS Boards
   switch_to_168_MHz(); // Zur Unterstützung von USB wird die Taktrate auf ein
                        // vielfaches von 42 MHz gesetzt
   initTimer();
   GUI_init(DEFAULT_BRIGHTNESS); // Initialisierung des LCD Boards mit Touch
   TP_Init(false);               // Initialisierung des LCD Boards mit Touch
   if (!checkVersionFlashFonts()) {
      Error_Handler(); //aus error.h ?
   }

   transport_t transport =
       ask_transport(); // Anwender waehlt am LCD: S7 (PF7) = USB-CDC, S6 (PF6)
                        // = UART-via-USB
   init_input(transport); // Verbindung aufgebaut (Handshake H/R/G)

   /* Hilfetext einmalig anzeigen und auf S5 warten, sobald die Verbindung
      steht -- erst dann das erste Bild einlesen. */
   show_s5_hint();
   wait_for_s_i(
       BUTTON_S5); // erst S5 (PF5) startet die Uebertragung des ersten Bilds

   while (1) {
      GUI_clear(LCD_BACKGROUND);
      int compression = 0; //standardmäßig keine Komprimierung
      int status = input_file_header();
      if (status == EOK) {
         // Check, ob 8 Bit RLE Bedingungen erfüllt sind
         status = check_8_bit_rle_requirements();
      }
      if (status == EOK) {
         //Check ob Komprimierung notwendig ist
         status = is_compression_nessecary();
      }
      if (status == IMG_SIZE_ERR) {
         //falls Komprimierung notwendig ist, prüfen ob möglich
         status = is_compression_possible();
      }
      if (status == COMP_SUPPORTED) {
         status = compression_init(); //warum => status = 1280 danach?
         compression = COMP_CASE;
      }
      if (status == UNSUPPORTED_FORMAT_ERR) {
         wait_for_s_i(BUTTON_S5);
      }
      if (status == EOK || status == COMP_CASE) {
         // liest, konvertiert, und speichert Palette
         status = read_convert_save_palette();
      }
      if (status == EOK) {
         status = travel_distance_to_pixelstart();
      }
      if (status == EOK) {
         status = draw_on_display(compression);
      }
      /* Naechste Datei oeffnen, BITMAP-Header einlesen + pruefen und auf dem
         Display ausgeben; danach wartet input_file_header() selbst ohne
         Textausgabe auf S5 (PF5) und loescht dann das Display -- ein
         Tastendruck (egal wie lange) genuegt fuer den naechsten Header. */
      // if (EOK != input_file_header()) {
      //    /* Fehler wurde bereits im Error-Handler auf dem LCD gemeldet und
      //       die laufende Operation abgebrochen; Meldung stehen lassen, erst
      //       S5 (PF5) fordert die naechste Datei an. */
      //    wait_for_s_i(BUTTON_S5);
      // }
      wait_for_s_i(BUTTON_S5);

      // Ausgabe des Bildes
      //-- Printen der Werte Farbe
      // beim Printen der Werte Farbe in neuer tabelle über originalen 8 bit
      //   Index adressieren
      // Sonderfälle abdecken bei 8-Bit einlesen
   }
}
// EOF