#!/usr/bin/env python3
"""Fetch the redistributable Japanese fallback font used by the H700 port.

Noto Sans JP is licensed under the SIL Open Font License 1.1. The subset OTF is
downloaded under the filename the engine expects (`NotoSansJP-Regular.ttf`);
FreeType detects the container format from the file header, not the extension.
"""
from pathlib import Path
import urllib.request

root = Path(__file__).resolve().parents[1]

files = {
    "NotoSansJP-Regular.ttf": "https://raw.githubusercontent.com/notofonts/noto-cjk/main/Sans/SubsetOTF/JP/NotoSansJP-Regular.otf",
    "NotoSansJP-LICENSE.txt": "https://raw.githubusercontent.com/notofonts/noto-cjk/main/Sans/LICENSE",
}

for name, url in files.items():
    target = root / name
    print(f"fetching {url} -> {target}")
    urllib.request.urlretrieve(url, target)
    print(f"  {target.stat().st_size} bytes")
