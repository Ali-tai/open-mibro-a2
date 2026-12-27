# Phase 0 — Dumper la flash (amorçage développeur)

But : lire les **16 Mo** de la flash PUYA PY25Q128HA pour obtenir (a) une **image de secours** et (b) les **pilotes + brochage + table de partitions**. À faire **une seule fois** par un développeur sur une montre ouverte.

## Méthode recommandée — pince SOIC-8 + CH341A (sans soudure)

### Matériel (~10 €)
- Programmateur **CH341A** (USB).
- **Pince de test SOIC-8** (clip) avec câble.
- (Windows) logiciel **AsProgrammer** ou **flashrom** (Linux/Windows).

### Étapes
1. Montre **éteinte**, débranchée de la charge.
2. Clipser la pince sur la **PY25Q128HA** (unique puce SOIC-8, 8 pattes). Patte 1 = repère (point) côté câble rouge du CH341A.
3. Lancer le logiciel, sélectionner le type **SPI** → **auto-détection**.
4. Vérifier l'**ID JEDEC** : une PY25Q128 répond `0x85 0x60 0x18` (PUYA, 128 Mbit). Si l'ID est lu → le câblage est bon.
5. **Read** → sauver en `stock_full.bin` (doit faire **16 777 216 octets**).
6. **Lire une 2ᵉ fois** et comparer (`fc` / `sha256`) : les deux dumps doivent être **identiques** (sinon mauvais contact → recommencer).

> ⚠️ **Rétro-alimentation** : lire une flash in-circuit peut alimenter le SoC par la pince. En général OK pour une **lecture**. Si l'ID ne se lit pas ou le dump est instable, il faut isoler la puce (dessouder) — on verra à ce moment-là.

### Vérifier si la flash est chiffrée
Une fois `stock_full.bin` obtenu :
- `strings stock_full.bin | head` → si on voit des chaînes lisibles (noms de fonctions RT-Thread, "LVGL", chemins), la flash est **en clair** → on pourra extraire les pilotes. 🎉
- Si tout est entropie aléatoire → **chiffrée** (SiFli FlashSec). Le dump reste une image de secours valable, mais l'extraction des pilotes serait bloquée (on cherchera un autre angle).

## Méthode alternative — UART ROM bootloader

Voir [protocol.md](protocol.md). Nécessite un adaptateur **USB-UART 1,8 V** + identification des pads au multimètre. Plus délicat ; documenté pour référence.

## Après le dump

Envoyer / analyser `stock_full.bin` avec `tools/analyze_dump.py` :
- extraction de la table de partitions,
- repérage des séquences d'init écran (motifs de registres),
- repérage des tables de brochage / pinmux.
