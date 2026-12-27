#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
flash_ota.py — flasher OpenMibro par Bluetooth (STUB, Phase 2).

Dépendances: pip install bleak
Usage:       python flash_ota.py --image openmibro-app.bin --name XPAW015

⚠️ STUB : le packaging OTA (AES-128-CTR + CRC32 + MD5, cf. docs/protocol.md)
reste à finaliser après le dump de Phase 0. Ne pas utiliser sur une vraie
montre tant que ce n'est pas complété et testé.

Règle de sûreté : ne cibler QUE la partition applicative, jamais bootloader/DFU.
"""
import argparse, asyncio, sys

NUS    = "6e400001-b5a3-f393-e0a9-e50e24dcca9e"
NUS_RX = "6e400002-b5a3-f393-e0a9-e50e24dcca9e"  # write
NUS_TX = "6e400003-b5a3-f393-e0a9-e50e24dcca9e"  # notify
SLICE  = 1024

def build_ota_package(image: bytes, aes_key: bytes) -> bytes:
    """TODO(Phase 2): en-tête OTA + AES-128-CTR + CRC32 + MD5, cible = APP uniquement."""
    raise NotImplementedError("Packaging OTA à implémenter après analyse du dump.")

async def run(name, image_path):
    try:
        from bleak import BleakScanner, BleakClient
    except ImportError:
        sys.exit("Installe bleak : pip install bleak")
    img = open(image_path, "rb").read()
    print(f"Image: {image_path} ({len(img)} octets)")
    print(f"Recherche de {name}…")
    dev = await BleakScanner.find_device_by_filter(lambda d, a: (d.name or "").startswith(name))
    if not dev:
        sys.exit("Montre introuvable. Assure-toi qu'elle n'est pas connectée à l'app officielle.")
    async with BleakClient(dev) as cli:
        print("Connecté:", dev.address)
        def on_notify(_, data): print("←", data.hex(" "))
        await cli.start_notify(NUS_TX, on_notify)
        # pkg = build_ota_package(img, aes_key=...)   # TODO Phase 2
        # for i in range(0, len(pkg), SLICE):
        #     await cli.write_gatt_char(NUS_RX, pkg[i:i+SLICE], response=False)
        print("STUB — packaging OTA non implémenté (Phase 2). Rien n'a été écrit sur la montre.")

if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("--image", required=True)
    ap.add_argument("--name", default="XPAW015")
    a = ap.parse_args()
    asyncio.run(run(a.name, a.image))
