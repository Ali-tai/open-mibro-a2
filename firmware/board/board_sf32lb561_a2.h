/*
 * Board support — Mibro Watch A2 (XPAW015) — SiFli SF32LB561
 *
 * Valeurs CONFIRMÉES renseignées ; le reste est marqué TODO et sera
 * complété depuis le dump de la flash (Phase 0, voir docs/dumping.md).
 *
 * NE PAS flasher tant que les TODO écran/tactile/pinmux ne sont pas remplis :
 * une image sans init écran correcte démarre sur un écran noir.
 */
#ifndef BOARD_SF32LB561_A2_H
#define BOARD_SF32LB561_A2_H

/* ---- SoC ---- */
#define BOARD_SOC                 "SF32LB561"
/* Cortex-M33 HCPU + LCPU, GPU 2D, ~4 Mo PSRAM, BLE 5.3 */

/* ---- Flash externe (CONFIRMÉ) ---- */
#define BOARD_FLASH_PART          "PY25Q128HA"   /* PUYA SPI/QSPI NOR */
#define BOARD_FLASH_SIZE          (16u * 1024 * 1024)   /* 16 Mo / 128 Mbit */
#define BOARD_FLASH_JEDEC_ID      0x856018       /* à confirmer à la lecture */
#define BOARD_FLASH_QSPI          1

/* ---- Écran (module CONFIRMÉ, contrôleur À CONFIRMER) ---- */
#define BOARD_LCD_MODULE          "SY139T001A"   /* rond 1.39" */
#define BOARD_LCD_W               360            /* présumé — confirmer au dump */
#define BOARD_LCD_H               360            /* présumé — confirmer au dump */
#define BOARD_LCD_IF              "QSPI"         /* présumé */
/* TODO(dump): contrôleur exact (ST77916 ? GC9C01 ? SH8601 ?) + séquence d'init */
/* TODO(dump): BOARD_LCD_PIN_{CS,CLK,D0..D3,DC,RST,TE} */
/* TODO(dump): rétroéclairage — BOARD_LCD_BL_PIN + canal PWM */

/* ---- Tactile (À CONFIRMER) ---- */
/* TODO(dump/relevé): contrôleur (CST8xx ?), adresse I2C, pins SDA/SCL/INT/RST */

/* ---- Batterie (CONFIRMÉ) ---- */
#define BOARD_BATT_MAH            350
#define BOARD_BATT_NOM_MV         3800
#define BOARD_BATT_FULL_MV        4350
/* TODO(dump): PMU/charger, pin de mesure ADC batterie */

/* ---- Divers (TODO dump) ---- */
/* bouton(s), vibreur, capteur cardio : pins à extraire */

/* ---- Partitions flash (TODO dump) ----
 * Règle de sûreté : OpenMibro ne réécrit QUE l'applicatif.
 * Bootloader + DFU restent intacts (retour arrière par BLE toujours possible).
 */
/* #define PART_BOOTLOADER_ADDR ...  (NE PAS écrire)
 * #define PART_DFU_ADDR        ...  (NE PAS écrire)
 * #define PART_APP_ADDR        ...  (notre firmware)
 * #define PART_APP_SIZE        ...
 */

#endif /* BOARD_SF32LB561_A2_H */
