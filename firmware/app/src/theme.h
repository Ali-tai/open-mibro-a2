/* Thème : couleurs, polices et icônes. C'est le premier fichier à modifier
 * pour changer le style de la montre. */
#pragma once
#include "lvgl.h"

#define SCR 360                       /* écran rond 360 x 360 de la Mibro A2 */
#define CX  (SCR / 2)

LV_FONT_DECLARE(f18) LV_FONT_DECLARE(f22) LV_FONT_DECLARE(f30)
LV_FONT_DECLARE(f56) LV_FONT_DECLARE(f104) LV_FONT_DECLARE(f150)
LV_FONT_DECLARE(ic24) LV_FONT_DECLARE(ic32)

#define C_BG     lv_color_hex(0x000000)
#define C_CARD   lv_color_hex(0x181B20)
#define C_CARD2  lv_color_hex(0x2A2F37)
#define C_TEXT   lv_color_hex(0xF6F7F9)
#define C_MUTED  lv_color_hex(0x9AA3B0)
#define C_INK    lv_color_hex(0x0B0D10)

#define ACCENTS 8
extern const uint32_t accent_hex[ACCENTS];
lv_color_t accent(void);              /* couleur choisie par l'utilisateur */

/* Icônes Tabler, codées en UTF-8 */
#define I_WALK   "\xEE\xB2\x87"
#define I_BEAT   "\xEE\xBE\x92"
#define I_HEART  "\xEE\xAA\xBE"
#define I_BATT   "\xEE\xA8\xB0"
#define I_CLOUD  "\xEE\xA9\xB6"
#define I_SUN    "\xEE\xAC\xB0"
#define I_RAIN   "\xEE\xA9\xB2"
#define I_CHRONO "\xEF\xBE\x9B"
#define I_HOUR   "\xEE\xBE\x93"
#define I_MSG    "\xEE\xAB\xAF"
#define I_BULB   "\xEE\xA9\x91"
#define I_STYLE  "\xEE\xAC\x81"
#define I_RUN    "\xEE\xB2\x82"
#define I_FLAME  "\xEE\xB0\xAC"
#define I_PLAY   "\xEE\xB5\x86"
#define I_PAUSE  "\xEE\xB5\x85"
#define I_NEXT   "\xEE\xB5\x89"
#define I_PREV   "\xEE\xB5\x88"
#define I_BELL   "\xEE\xA8\xB5"
#define I_PHONE  "\xEE\xAC\x89"
#define I_RESET  "\xEE\xAC\x93"
#define I_PLUS   "\xEE\xAC\x8B"
#define I_MINUS  "\xEE\xAB\xB2"
#define I_FLAG   "\xEE\xAA\xA6"
#define I_CHECK  "\xEE\xA9\x9E"
#define I_TRASH  "\xEE\xAD\x81"
#define I_MAIL   "\xEE\xAB\xA5"
#define I_CAL    "\xEE\xA9\x93"
#define I_MUSIC  "\xEE\xAB\xBC"
#define I_SETTINGS "\xEE\xAC\xA0"
#define I_LUNGS  "\xEE\xBD\xA2"
