# firmware/

Interface libre (LVGL) + portage OpenSiFli pour SF32LB561.

- `app/`   notre interface (cadrans, menu orbital, apps, modèle batterie 350 mAh).
           Déjà fonctionnelle en simulateur ; `port_sf32/` cible la puce.
- `board/` support carte A2 : `board_sf32lb561_a2.h` (flash 16 Mo confirmée,
           écran/tactile/pinmux à compléter depuis le dump — Phase 0).

## Construire (après Phase 0)
1. Cloner OpenSiFli SDK.
2. Renseigner les TODO de `board/board_sf32lb561_a2.h` depuis l'analyse du dump.
3. `scons --board=sf32lb561-a2` (cible à finaliser) → `openmibro-app.bin`.

Tant que l'init écran + le brochage ne sont pas renseignés, l'image démarrera
sur un écran noir : NE PAS flasher avant.
