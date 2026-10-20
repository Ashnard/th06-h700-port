#!/usr/bin/env python3
"""Fetch the SDL stack sources used for the H700 package build."""
from pathlib import Path
import urllib.request

out = Path("/tmp/sdlbuild")
out.mkdir(parents=True, exist_ok=True)

files = {
    "SDL2-2.30.9.tar.gz": "https://www.libsdl.org/release/SDL2-2.30.9.tar.gz",
    "SDL2_image-2.8.2.tar.gz": "https://www.libsdl.org/projects/SDL_image/release/SDL2_image-2.8.2.tar.gz",
    "SDL2_ttf-2.22.0.tar.gz": "https://www.libsdl.org/projects/SDL_ttf/release/SDL2_ttf-2.22.0.tar.gz",
}

for name, url in files.items():
    target = out / name
    if target.exists():
        print(f"already present: {target}")
        continue
    print(f"fetching {url}")
    urllib.request.urlretrieve(url, target)
    print(f"  {target.stat().st_size} bytes")
