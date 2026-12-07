"""Schriften aus build/extras/fonts ins Flatpak legen (Liste fonts-index.json, Lizenzen dazu).

    python3 install-fonts.py <quelle> <schriftziel> <lizenzziel>
"""
import json
import os
import re
import shutil
import sys

src, dst, lic = sys.argv[1:4]
index = json.load(open(os.path.join(src, 'fonts-index.json'), encoding='utf-8'))
folders = set()
for font in index:
    folder, name = font['file'].split('/', 1)
    os.makedirs(os.path.join(dst, folder), exist_ok=True)
    shutil.copy(os.path.join(src, folder, name), os.path.join(dst, folder, name))
    folders.add(folder)
for folder in folders:
    for name in os.listdir(os.path.join(src, folder)):
        if re.search(r'(OFL|LICEN[CS]E|UFL|GUST)', name, re.I):
            os.makedirs(os.path.join(lic, folder), exist_ok=True)
            shutil.copy(os.path.join(src, folder, name), os.path.join(lic, folder, name))
print(len(index), 'Schriftdateien in', len(folders), 'Familien')
