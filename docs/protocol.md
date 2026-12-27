# Protocole BLE / OTA (rétro-ingénierie)

Observé sur `XPAW015` (firmware stock V1.60) via sonde BLE lecture seule et décompilation de l'app officielle. **Aucune valeur de clé propriétaire n'est publiée ici** (voir note en bas).

## Services BLE

- **Nordic UART Service (NUS)** : `6e400001-b5a3-f393-e0a9-e50e24dcca9e`
  - TX `6e400003-…`, RX `6e400002-…`
- **Service custom SiFli** : `00000000-0000-00XX-6473-5f696c666973` (les octets `6473 5f69 6c66 6973` = ASCII `"sifli_s"`).

À la connexion, la montre pousse des trames de la famille **`0xAB`** (protocole Xiaoxun), sans handshake d'authentification sur le canal data. Exemple : `ab 00 06 ff 20 80 04 03 0b`.

## OTA / mise à jour firmware

D'après le SDK embarqué dans l'app (`com.sifli.*`, `com.xiaoxun.module.ota`) :

- Transfert par **tranches** (slices) avec **CRC** + padding (cf. `SFFile`).
- Intégrité : **CRC32 + MD5**.
- Chiffrement du paquet : **AES-128-CTR**.
- **Pas de signature RSA sur le chemin OTA** → une image correctement formée est acceptée (le RSA de l'app sert à l'API serveur / anti-tamper, pas au flash).
- Le canal **DFU est en écriture seule** : on peut écrire, pas lire la flash (d'où la nécessité de la pince en Phase 0).

## Implications pour le projet

1. **Installable par BLE** : oui, en reconstruisant un paquet OTA valide (CRC32 + MD5 + AES-128-CTR).
2. **Règle de sécurité** : ne flasher **que la partition applicative**, jamais le bootloader/DFU → l'utilisateur garde toujours un retour arrière par Bluetooth (voir [recovery.md](recovery.md)).
3. **Secure-boot** : à vérifier depuis le dump. S'il est actif, une image non signée ne démarrera pas.

## Note légale / clé AES

L'app officielle contient une clé AES-128 « en dur » pour le packaging OTA. **Elle n'est pas incluse dans ce dépôt.** Publier une clé extraite d'un logiciel tiers pose un problème de droit (contournement). Le flasher de ce projet attend que la clé soit fournie **localement par l'utilisateur** (dérivée de sa propre copie de l'app), ou qu'une voie non chiffrée soit mise en évidence par l'analyse du dump. Voir `flasher/` et `SAFETY.md`.
