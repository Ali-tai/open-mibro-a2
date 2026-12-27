# Retour à l'origine (recovery)

Le principe de sûreté du projet : **on ne touche jamais au bootloader ni au DFU**. Tant qu'ils sont intacts, la montre peut toujours recevoir un nouveau firmware par Bluetooth — donc il y a toujours un retour arrière **sans ouvrir**.

## Option 1 — App officielle Mibro (le plus simple)
1. Réinstalle **Mibro Fit**, connecte la montre.
2. L'app détecte la montre et peut **repousser le firmware d'origine** (OTA officiel).
   - Note : l'OTA officiel ne sert une image que s'il considère une version disponible ; selon les cas il faudra passer par le SAV ou le mode réparation de l'app.

## Option 2 — Re-flash de ta propre sauvegarde
Si tu as fait le dump de Phase 0 (`stock_full.bin`), tu peux le réécrire :
- **Par pince CH341A** (montre ouverte) : restauration totale, infaillible.
- **Par BLE** : re-flasher la partition applicative d'origine extraite de ton dump.

## Option 3 — Secours matériel (dernier recours)
Mode téléchargement **UART ROM** du SF32LB561 (voir [protocol.md](protocol.md)) : même une partition applicative cassée se re-flashe, tant que le bootloader ROM répond.

## ⚠️ Ce qui pourrait vraiment briquer (et qu'on évite par conception)
- Écraser le **bootloader** ou le **DFU** → plus de retour par BLE. **Le firmware OpenMibro ne les touche pas.**
- **Secure-boot actif** + image non signée → ne démarre pas (mais reste re-flashable tant que le DFU vit).

> ⚠️ **Ne distribue jamais le firmware d'origine de Mibro.** Chacun garde **sa** sauvegarde pour **sa** montre.
