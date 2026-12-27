# Installer OpenMibro par Bluetooth (utilisateur final)

> ⚠️ Disponible une fois les **Phases 0-2 terminées**. Pour l'instant c'est la cible, pas encore prêt. Lis [SAFETY.md](../SAFETY.md).

Pas besoin d'ouvrir la montre. Deux variantes du flasher :

## A. Web Bluetooth (recommandé, zéro installation)
1. Ouvre `flasher/web/index.html` (hébergé en HTTPS) dans **Chrome/Edge** (desktop ou Android ; Web Bluetooth **non supporté sur iOS**).
2. Mets la montre en mode appairage / assure-toi qu'elle n'est pas connectée à l'app officielle.
3. Clique **Connecter**, choisis `XPAW015`.
4. Choisis l'image `openmibro-app.bin`, clique **Flasher**.
5. Attends la fin + le redémarrage de la montre.

## B. Ligne de commande (Python)
```bash
pip install bleak
python flasher/py/flash_ota.py --image openmibro-app.bin --name XPAW015
```

## Revenir à l'origine
Voir [recovery.md](recovery.md) — restauration via l'app Mibro officielle (qui repousse le firmware stock) ou re-flash de ta propre sauvegarde.

## Compatibilité
- Modèle : **Mibro Watch A2 / XPAW015** uniquement. **Ne pas** tenter sur un autre modèle : brochage/écran différents.
- iOS ne supporte pas Web Bluetooth → utiliser un PC/Android pour flasher.
