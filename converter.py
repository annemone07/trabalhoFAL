"""Converte uma foto qualquer para PGM P2 (texto), em tons de cinza, com no maximo 256 px.
Uso: python converter.py foto.jpg saida.pgm   (precisa de: pip install pillow)"""
import sys
from PIL import Image


def main():
    if len(sys.argv) != 3:
        print("Uso: python converter.py foto.jpg saida.pgm")
        sys.exit(1)

    img = Image.open(sys.argv[1]).convert("L")   # tons de cinza
    img.thumbnail((256, 256))                    # no maximo 256 px, mantendo a proporcao
    w, h = img.size
    px = list(img.tobytes())                     # um valor de 0 a 255 por pixel

    with open(sys.argv[2], "w") as f:
        f.write(f"P2\n{w} {h}\n255\n")
        for i in range(h):
            f.write(" ".join(map(str, px[i * w:(i + 1) * w])) + "\n")

    print(f"Pronto: {sys.argv[2]} ({w}x{h} pixels)")


main()
