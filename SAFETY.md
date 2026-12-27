# Sécurité & avertissements

- Projet **communautaire**, non affilié à Mibro / Xiaoxun / ZhenShi. **Aucune garantie.** Tu agis à tes risques.
- Modifier le firmware **annule la garantie** et peut rendre la montre inutilisable.
- **Batterie lithium** : si tu ouvres la montre (réservé au développeur en Phase 0), ne jamais percer/plier/chauffer la batterie. Travaille montre éteinte, hors charge.
- **Tension 1,8 V** : les E/S du SF32LB561 sont en 1,8 V. Un adaptateur 3,3 V branché sur une broche peut détruire la puce.
- **Règle d'or anti-brique** : on ne réécrit **que la partition applicative**. Bootloader et DFU restent intacts → retour arrière par Bluetooth toujours possible.
- **Secure-boot** : si le dump montre qu'il est actif, un firmware non signé ne démarrera pas. On arrête là plutôt que de risquer les montres des autres.
- **Droit d'auteur** : ne redistribue jamais le firmware d'origine de Mibro ni une clé extraite de leur app. Chacun fait sa propre sauvegarde pour sa propre montre.
- **Compatibilité stricte** : Mibro Watch A2 / `XPAW015` uniquement.
