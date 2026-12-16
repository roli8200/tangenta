#!/usr/bin/env python3
"""Stiltransfer AdaIN: Encoder und Decoder nach ONNX umwandeln (packaging/models/adain-*.onnx).

Herkunft (ROKA 16.12.2026: alles, was der Bau braucht, liegt im Repository oder wird mit fester Prüfsumme geladen):
  Verfahren  X. Huang, S. Belongie, «Arbitrary Style Transfer in Real-time with Adaptive Instance Normalization»,
             ICCV 2017; Original in Torch: https://github.com/xunhuang1995/AdaIN-style (MIT)
  Gewichte   https://github.com/naoto0804/pytorch-AdaIN, Release v0.0.0 (MIT, Copyright (c) 2018 Naoto Inoue):
             vgg_normalised.pth (VGG-19 von K. Simonyan, A. Zisserman, Visual Geometry Group Oxford, unter Creative
             Commons Attribution veröffentlicht, normalisiert) und decoder.pth (laut AdaIN-Arbeit trainiert mit
             MS-COCO als Inhalt und WikiArt als Stil). Adressen und SHA-256: packaging/third-party-downloads.json
             (Eintrag adain-weights). Eigenes Training: keines, nur Umwandlung.
  Lizenz     packaging/LICENSE-AdaIN.txt (liegt jedem Paket bei)

Der Bau braucht dieses Skript nicht: die ONNX-Dateien liegen im Repository, ihre SHA-256 stehen in
src/core/Matting.cpp (styleEncoderModel, styleDecoderModel) und package-windows.ps1 prüft sie. Erzeugt wurden sie
am 01.12.2026 mit Python 3.13, torch 2.15.0+cpu, onnx 1.23.2 (opset 17). Eine andere torch-Fassung kann
byteweise andere Dateien ergeben; dann die Prüfsummen in Matting.cpp nachführen.

    python -m venv .venv && .venv/Scripts/pip install torch --index-url https://download.pytorch.org/whl/cpu
    .venv/Scripts/pip install onnx numpy
    .venv/Scripts/python tools/models/adain-export.py [--weights <ordner>] [--out packaging/models]

Ohne --weights lädt das Skript die beiden .pth-Dateien nach build/adain-weights und prüft die SHA-256.
"""
import argparse
import hashlib
import json
import os
import sys
import urllib.request

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
DOWNLOADS = os.path.join(ROOT, 'packaging', 'third-party-downloads.json')


def sha256(path):
    h = hashlib.sha256()
    with open(path, 'rb') as f:
        for block in iter(lambda: f.read(1 << 20), b''):
            h.update(block)
    return h.hexdigest()


def fetch_weights(folder):
    """Die beiden Gewichtsdateien laden (feste Adresse aus third-party-downloads.json) und prüfen."""
    entry = next(e for e in json.load(open(DOWNLOADS, encoding='utf-8'))['downloads'] if e['id'] == 'adain-weights')
    os.makedirs(folder, exist_ok=True)
    for item in [entry] + entry.get('extra', []):
        path = os.path.join(folder, os.path.basename(item['archive']))
        if not os.path.exists(path) or sha256(path) != item['sha256']:
            print('Lade', item['url'])
            urllib.request.urlretrieve(item['url'], path + '.part')
            os.replace(path + '.part', path)
        if sha256(path) != item['sha256']:
            sys.exit('Prüfsumme falsch: ' + path)
    return folder


def nets():
    import torch.nn as nn
    conv = lambda i, o: [nn.ReflectionPad2d((1, 1, 1, 1)), nn.Conv2d(i, o, (3, 3)), nn.ReLU()]
    pool = lambda: nn.MaxPool2d((2, 2), (2, 2), (0, 0), ceil_mode=True)
    # VGG-19 (normalisiert) wie in pytorch-AdaIN/net.py; der Encoder nimmt die ersten 31 Schichten (bis relu4_1)
    vgg = nn.Sequential(
        nn.Conv2d(3, 3, (1, 1)),
        *conv(3, 64), *conv(64, 64), pool(),
        *conv(64, 128), *conv(128, 128), pool(),
        *conv(128, 256), *conv(256, 256), *conv(256, 256), *conv(256, 256), pool(),
        *conv(256, 512), *conv(512, 512), *conv(512, 512), *conv(512, 512), pool(),
        *conv(512, 512), *conv(512, 512), *conv(512, 512), *conv(512, 512),
    )
    up = lambda: nn.Upsample(scale_factor=2, mode='nearest')
    decoder = nn.Sequential(
        *conv(512, 256), up(),
        *conv(256, 256), *conv(256, 256), *conv(256, 256), *conv(256, 128), up(),
        *conv(128, 128), *conv(128, 64), up(),
        *conv(64, 64),
        nn.ReflectionPad2d((1, 1, 1, 1)), nn.Conv2d(64, 3, (3, 3)),
    )
    return vgg, decoder


def export(weights, out):
    import torch
    import torch.nn as nn
    vgg, decoder = nets()
    vgg.load_state_dict(torch.load(os.path.join(weights, 'vgg_normalised.pth'), map_location='cpu'))
    decoder.load_state_dict(torch.load(os.path.join(weights, 'decoder.pth'), map_location='cpu'))
    encoder = nn.Sequential(*list(vgg.children())[:31]).eval()
    decoder.eval()
    os.makedirs(out, exist_ok=True)
    torch.onnx.export(encoder, torch.rand(1, 3, 256, 256), os.path.join(out, 'adain-encoder.onnx'),
                      input_names=['image'], output_names=['features'],
                      dynamic_axes={'image': {2: 'h', 3: 'w'}, 'features': {2: 'fh', 3: 'fw'}}, opset_version=17, dynamo=False)
    torch.onnx.export(decoder, torch.rand(1, 512, 32, 32), os.path.join(out, 'adain-decoder.onnx'),
                      input_names=['features'], output_names=['image'],
                      dynamic_axes={'features': {2: 'fh', 3: 'fw'}, 'image': {2: 'h', 3: 'w'}}, opset_version=17, dynamo=False)
    for name in ('adain-encoder.onnx', 'adain-decoder.onnx'):
        path = os.path.join(out, name)
        print(name, os.path.getsize(path), sha256(path))


def main():
    parser = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    parser.add_argument('--weights', help='Ordner mit vgg_normalised.pth und decoder.pth (sonst laden)')
    parser.add_argument('--out', default=os.path.join(ROOT, 'packaging', 'models'))
    args = parser.parse_args()
    weights = args.weights or fetch_weights(os.path.join(ROOT, 'build', 'adain-weights'))
    export(weights, args.out)


if __name__ == '__main__':
    main()
