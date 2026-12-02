"""Convert a PGM image to JPEG.
Usage: python pgm_to_jpeg.py input.pgm output.jpg
Requires: pip install pillow
"""
import sys
from PIL import Image


def main():
    if len(sys.argv) != 3:
        print("Usage: python pgm_to_jpeg.py input.pgm output.jpg")
        sys.exit(1)

    img = Image.open(sys.argv[1]).convert("L")
    img.thumbnail((256, 256))
    img.save(sys.argv[2], format="JPEG", quality=95)

    print(f"Done: {sys.argv[2]} ({img.width}x{img.height} pixels)")


main()