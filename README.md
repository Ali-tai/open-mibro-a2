# OpenMibro A2

Firmware **open-source et modifiable** pour la montre **Mibro Watch A2** (nom Bluetooth `XPAW015`, SoC SiFli **SF32LB561**), pensé pour être **installé par Bluetooth sans ouvrir la montre**.

> ⚠️ Projet communautaire, **non affilié à Mibro / Xiaoxun / ZhenShi**. Usage à tes propres risques. Voir [SAFETY.md](SAFETY.md).

## À propos

Les montres connectées à bas coût sont des **appareils fermés** : on subit l'interface du fabricant, sans possibilité de la modifier. Ce projet est né d'une idée simple : **reprendre le contrôle de sa propre montre**. L'objectif est de offrir une interface **libre, belle et entièrement personnalisable**, et surtout de la rendre installable par **n'importe qui, par Bluetooth, sans tournevis ni soudure**.

Autrement dit : un développeur ouvre **une** montre **une seule fois** pour en extraire ce qu'il faut (pilotes + image de secours) ; ensuite, **toute la communauté** en profite sans jamais ouvrir la sienne. Le code, la doc et les outils sont ici, ouverts à tous — pour que chacun puisse personnaliser sa montre, contribuer, ou porter le projet sur d'autres modèles.

## Auteur

Créé et maintenu par **Ali** ([@Ali-tai](https://github.com/Ali-tai)).
Contributions bienvenues — ouvre une *issue* ou une *pull request*.

## Objectif

Permettre à n'importe qui de remplacer l'interface de sa Mibro Watch A2 par un firmware libre et personnalisable — **sans tournevis, sans soudure, juste par Bluetooth** — tout en gardant un chemin de retour à l'origine.

La distinction clé du projet :

| Qui | Ce qu'il fait | Ouvre la montre ? |
|-----|---------------|-------------------|
| **Développeur** (amorçage, 1 seule fois) | Dumpe la flash d'une montre pour extraire pilotes + image de secours | **Oui, une fois** |
| **Utilisateur final** | Flashe le firmware libre par Bluetooth | **Non, jamais** |

## État du projet

- [x] Identification matérielle (SoC, flash, écran, batterie) — voir [docs/hardware.md](docs/hardware.md)
- [x] Rétro-ingénierie du protocole BLE / OTA — voir [docs/protocol.md](docs/protocol.md)
- [x] Interface LVGL complète (6 cadrans, menu, apps) — `firmware/app/`
- [ ] **Phase 0 — Dump de la flash** (pilotes + image de secours) — voir [docs/dumping.md](docs/dumping.md) ⬅️ *bloquant*
- [ ] Phase 1 — Portage sur OpenSiFli avec le vrai board config
- [ ] Phase 2 — Flasher BLE (Web Bluetooth) — `flasher/`
- [ ] Phase 3 — Release GitHub (images + doc)

## Matériel ciblé

- **Montre** : Mibro Watch A2 / `XPAW015` (FCC `2BAYW-XPAW015`)
- **SoC** : SiFli SF32LB561 (ARM Cortex-M33, BLE 5.3)
- **Flash** : PUYA PY25Q128HA (SPI NOR 16 Mo)
- **Écran** : module rond 1.39" `SY139T001A` (360×360 présumé)
- **Batterie** : 350 mAh, 3,8 V nom. / 4,35 V

## Structure

```
firmware/   Firmware libre (interface LVGL + port OpenSiFli pour SF32LB561)
  app/      Notre interface (cadrans, menu, apps)
  board/    Support carte : flash 16 Mo, QSPI, brochage (à compléter depuis le dump)
flasher/    Installeur par Bluetooth
  web/      Page Web Bluetooth (zéro installation)
  py/       Flasher en ligne de commande (Python + bleak)
docs/       Matériel, dump, protocole, flash, secours
tools/      Scripts utilitaires (analyse du dump, packaging OTA)
```

## Licence

Code de ce dépôt : **Apache-2.0** (comme le SiFli-SDK). Voir [LICENSE](LICENSE).
Le firmware d'origine de Mibro **n'est pas** et **ne sera pas** redistribué ici (propriété de l'éditeur).
