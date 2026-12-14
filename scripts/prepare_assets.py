"""Expand the six production textures into the renderer's tightly packed RGB(A) format."""
from pathlib import Path

from PIL import Image


ROOT = Path(__file__).resolve().parents[1]
FORMATS = {
    "sea": ((1672, 941), "RGB"),
    "fish": ((1650, 1050), "RGBA"),
    "tanzaku": ((480, 1616), "RGB"),
    "side0": ((3320, 584), "RGB"),
    "side1": ((3320, 584), "RGB"),
    "face": ((560, 584), "RGB"),
}


def prepare():
    dest = ROOT / "build" / "assets"
    dest.mkdir(exist_ok=True, parents=True)
    for name, (size, mode) in FORMATS.items():
        src = ROOT / "assets" / f"{name}.png"
        with Image.open(src) as image:
            if image.size != size:
                raise ValueError(f"{src.name}: expected {size}, got {image.size}")
            target = dest / f"{name}.{mode.lower()}"
            target.write_bytes(image.convert(mode).tobytes())


if __name__ == "__main__":
    prepare()
