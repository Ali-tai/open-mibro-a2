# Matériel — Mibro Watch A2 (XPAW015)

Relevé confirmé sur une unité ouverte (décembre 2026).

## Composants identifiés

| Fonction | Référence | Notes |
|----------|-----------|-------|
| SoC | **SiFli SF32LB561** | ARM Cortex-M33 ~240 MHz + petit cœur, GPU 2D, ~4 Mo PSRAM, 512 Ko flash interne, BLE 5.3. Sous blindage + sticker QR. |
| Flash externe | **PUYA PY25Q128HA** | SPI/QSPI NOR **16 Mo (128 Mbit)**. SOIC-8. **Contient tout le firmware.** |
| Écran | module **SY139T001A** (rév. `VG-SY139T001A_V1`) | Rond 1.39". Résolution présumée 360×360. Contrôleur sur COF (non marqué sur la carte). |
| Tactile | *à confirmer* | Probable I²C (famille CST8xx). Réf. à relever près du petit connecteur de nappe. |
| Batterie | ZWD602222U | 350 mAh, 3,8 V nom. / 4,35 V, 1,33 Wh. |
| Bluetooth | V5.3 | NUS + service custom SiFli. |

## Certifications

- FCC ID : `2BAYW-XPAW015`
- TELEC : `219-239199`
- Fabricant : ZhenShi Information Technology (Shanghai/Shenzhen)

## Connecteurs sur la carte

- **Connecteur large** : nappe écran (QSPI).
- **Petit connecteur** : nappe tactile.
- **Pads de test ronds** (bord gauche) : UART/SWD présumés — non étiquetés, à identifier au multimètre si on passe par la méthode UART.

## Pilotes déjà disponibles dans OpenSiFli (candidats)

Le SDK SiFli fournit des pilotes prêts pour cette famille de puces, notamment :
écran **RM69090**, tactile **FT3168** (famille FocalTech), ampli **AW8155**, board de
référence `eh-lb56xu`. Si le dump confirme un de ces contrôleurs (ou un proche),
le pilote existe déjà — il ne restera « que » le brochage à adapter. À confirmer
par le dump (le module A2 est un SY139, pas forcément identique au board de réf.).

## À compléter depuis le dump de la flash (Phase 0)

- [ ] Contrôleur écran exact + **séquence d'init** (registres)
- [ ] **Brochage GPIO** : écran (QSPI data/clk/cs/dc/reset), rétroéclairage (PWM), tactile (I²C + int/reset), bouton, vibreur, capteur cardio
- [ ] Contrôleur tactile + adresse I²C
- [ ] Config PMU / charge
- [ ] **Statut secure-boot** (déterminant pour la faisabilité)
- [ ] Table de partitions de la flash (où commence l'applicatif vs bootloader/DFU)
