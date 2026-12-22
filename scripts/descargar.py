"""Descarga la red de Amazon de SNAP y la deja descomprimida en data/."""
import gzip
import os
import shutil
import sys
import urllib.request

URL = "https://snap.stanford.edu/data/bigdata/communities/"
FICHEROS = ["com-amazon.ungraph.txt", "com-amazon.all.dedup.cmty.txt"]

os.makedirs("data", exist_ok=True)
for nombre in FICHEROS:
    destino = os.path.join("data", nombre)
    comprimido = destino + ".gz"
    if os.path.exists(destino):
        print("Ya existe", destino)
        continue
    if not os.path.exists(comprimido):
        print("Descargando", nombre + ".gz ...")
        try:
            urllib.request.urlretrieve(URL + nombre + ".gz", comprimido + ".parcial")
            os.replace(comprimido + ".parcial", comprimido)
        except OSError as error:
            sys.exit(f"No se ha podido descargar: {error}\n"
                     "Bajadlo con el navegador desde https://snap.stanford.edu/data/com-Amazon.html\n"
                     "y guardad el .gz, sin descomprimir, en la carpeta data/")
    with gzip.open(comprimido, "rb") as origen, open(destino + ".parcial", "wb") as salida:
        shutil.copyfileobj(origen, salida)
    os.replace(destino + ".parcial", destino)
    print("Listo:", destino)
