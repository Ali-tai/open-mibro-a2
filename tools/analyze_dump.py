#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
analyze_dump.py — première analyse d'un dump de flash Mibro A2 (stock_full.bin, 16 Mo).

Usage:
    python analyze_dump.py stock_full.bin

Répond aux questions de la Phase 0 :
  - La flash est-elle en clair ou chiffrée ? (entropie par bloc)
  - Y a-t-il des chaînes lisibles (RT-Thread / LVGL / SiFli) ?
  - Repérage grossier de séquences d'init écran et de tables de partitions.
Lecture seule, 100 % hors-ligne.
"""
import sys, math, re, collections

BLK = 64 * 1024

def entropy(b):
    if not b: return 0.0
    c = collections.Counter(b); n = len(b)
    return -sum((v/n) * math.log2(v/n) for v in c.values())

def main(path):
    data = open(path, "rb").read()
    print(f"Fichier : {path}  ({len(data)} octets, {len(data)/1024/1024:.2f} Mo)")
    if len(data) != 16*1024*1024:
        print("  ⚠️ taille != 16 Mo — dump incomplet ? (attendu 16 777 216)")

    # 1) Entropie par bloc -> chiffré vs clair
    print("\n== Entropie par bloc de 64 Ko (8.0 = aléatoire/chiffré, <6 = structuré/clair) ==")
    high = low = 0
    for i in range(0, len(data), BLK):
        e = entropy(data[i:i+BLK])
        if e > 7.5: high += 1
        elif e < 6.0: low += 1
    tot = (len(data)+BLK-1)//BLK
    print(f"  blocs haute entropie (~chiffré/compressé) : {high}/{tot}")
    print(f"  blocs basse entropie (~code/clair)        : {low}/{tot}")
    if low == 0:
        print("  → Probablement CHIFFRÉE (FlashSec). Dump = image de secours valable, mais extraction pilotes bloquée.")
    else:
        print("  → Zones en clair présentes : extraction des pilotes jouable. 🎉")

    # 2) Chaînes révélatrices
    print("\n== Marqueurs (chaînes ASCII) ==")
    txt = re.findall(rb"[\x20-\x7e]{5,}", data)
    joined = b"\n".join(txt)
    for kw in (b"rt-thread", b"RT-Thread", b"LVGL", b"lv_", b"SiFli", b"sifli",
               b"SF32", b"st77", b"gc9", b"sh860", b"cst8", b"CST8", b"partition",
               b"bootloader", b"ftab", b"dfu", b"OTA"):
        n = joined.lower().count(kw.lower())
        if n: print(f"  {kw.decode(errors='replace'):14} : {n}")

    # 3) Repérage grossier de séquences d'init écran
    #    (beaucoup de contrôleurs : 0x11 sleep-out ... 0x29 display-on)
    print("\n== Indices init écran (motifs 0x11 .. 0x29 rapprochés) ==")
    hits = 0
    for m in re.finditer(rb"\x11", data):
        win = data[m.start():m.start()+512]
        if b"\x29" in win:
            hits += 1
    print(f"  fenêtres 0x11->0x29 : {hits} (indicatif, à confirmer manuellement)")

    # 4) Magic de table de partitions SiFli (ftab) — indicatif
    print("\n== Occurrences 'ftab' / tables ==")
    for mg in (b"ftab", b"FTAB", b"PTB\x00"):
        idx = data.find(mg)
        if idx >= 0: print(f"  {mg} @ 0x{idx:06X}")

    print("\nTerminé. Envoie la sortie + (si tu peux) le .bin pour l'analyse fine.")

if __name__ == "__main__":
    if len(sys.argv) != 2:
        print(__doc__); sys.exit(1)
    main(sys.argv[1])
