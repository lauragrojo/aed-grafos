"""Dibuja las graficas a partir de los CSV que genera el programa en C++."""
import csv
import os

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.ticker import FuncFormatter, PercentFormatter

ENTRADA, SALIDA = "resultados", "graficas"
AZUL, NARANJA, VERDE, AMARILLO = "#257de0", "#f47230", "#00b894", "#f2a600"
TEXTO, GRIS, REJILLA = "#191919", "#666666", "#e4e4e4"

TIPOS = [("normal", "Normal (misma categoría)", AZUL),
         ("azar", "Al azar", NARANJA),
         ("superventas", "Superventas", VERDE),
         ("mixta", "Mixta (un producto ajeno)", AMARILLO)]

plt.rcParams.update({"font.size": 11, "text.color": TEXTO, "axes.labelcolor": GRIS,
                     "xtick.color": GRIS, "ytick.color": GRIS, "lines.linewidth": 2})


def leer(nombre):
    with open(os.path.join(ENTRADA, nombre), encoding="utf-8") as f:
        return list(csv.DictReader(f))


def preparar(ax, titulo, eje_x, eje_y):
    ax.set_title(titulo, loc="left", fontsize=13, fontweight="bold", pad=12)
    ax.set_xlabel(eje_x)
    ax.set_ylabel(eje_y)
    ax.grid(axis="y", color=REJILLA, linewidth=0.8)
    ax.set_axisbelow(True)
    for lado in ("top", "right", "left"):
        ax.spines[lado].set_visible(False)
    ax.spines["bottom"].set_color(REJILLA)
    ax.tick_params(length=0)


def guardar(fig, nombre):
    fig.savefig(os.path.join(SALIDA, nombre), dpi=200, bbox_inches="tight", facecolor="white")
    plt.close(fig)
    print("Guardada", os.path.join(SALIDA, nombre))


def miles(x, _=None):
    return f"{x:,.0f}".replace(",", ".")


def grafica_saltos():
    filas = leer("saltos.csv")
    fig, ax = plt.subplots(figsize=(8, 4.5))
    for red, nombre, color in [("amazon", "Amazon", AZUL), ("aleatoria", "Red aleatoria", NARANJA)]:
        x = [int(f["saltos"]) for f in filas if f["red"] == red]
        y = [float(f["fraccion"]) for f in filas if f["red"] == red]
        ax.plot(x, y, color=color, marker="o", markersize=5, label=nombre)
    ax.yaxis.set_major_formatter(PercentFormatter(1, decimals=0))
    ax.set_ylim(bottom=0)
    preparar(ax, "A cuántos saltos están dos productos", "Saltos", "Parejas de productos")
    ax.legend(frameon=False)
    guardar(fig, "1_saltos.png")


def grafica_comparacion():
    grupos = {}
    for f in leer("comparacion.csv"):
        grupos.setdefault(int(f["distancia"]), []).append(f)
    x = sorted(d for d in grupos if len(grupos[d]) >= 5)
    fig, ax = plt.subplots(figsize=(8, 4.5))
    for columna, nombre, color in [("visitados_bfs", "BFS", AZUL),
                                   ("visitados_bidireccional", "BFS bidireccional", NARANJA)]:
        y = [sum(int(f[columna]) for f in grupos[d]) / len(grupos[d]) for d in x]
        ax.plot(x, y, color=color, marker="o", markersize=5, label=nombre)
    ax.set_yscale("log")
    ax.yaxis.set_major_formatter(FuncFormatter(miles))
    preparar(ax, "Trabajo de cada algoritmo según la distancia",
             "Distancia entre los dos productos (saltos)", "Vértices visitados (escala logarítmica)")
    ax.legend(frameon=False)
    guardar(fig, "2_bfs_bidireccional.png")


def grafica_cestas():
    filas = leer("cestas.csv")
    tope = max(float(f["media"]) for f in filas)
    cortes = [i for i in range(int(tope) + 2)]
    fig, ejes = plt.subplots(4, 1, figsize=(8, 8), sharex=True, sharey=True)
    for ax, (tipo, nombre, color) in zip(ejes, TIPOS):
        valores = [float(f["media"]) for f in filas if f["tipo"] == tipo]
        media = sum(valores) / len(valores)
        ax.hist(valores, bins=cortes, color=color, rwidth=0.9)
        ax.axvline(media, color=GRIS, linestyle=(0, (4, 3)), linewidth=1.5)
        preparar(ax, "", "", "Cestas")
        ax.set_title(f"{nombre}: media {media:.1f}".replace(".", ","), loc="left", fontsize=11)
    ejes[-1].set_xlabel("Distancia media entre los productos de la cesta (saltos)")
    fig.suptitle("Dispersión de cada tipo de cesta", x=0.125, ha="left", fontsize=13, fontweight="bold")
    fig.subplots_adjust(hspace=0.45, top=0.91)
    guardar(fig, "3_cestas.png")


def grafica_umbrales():
    filas = leer("umbrales.csv")
    fig, ejes = plt.subplots(1, 2, figsize=(11, 4.5), sharey=True)
    for ax, regla, titulo in [(ejes[0], "media", "Regla 1: distancia media"),
                              (ejes[1], "maxima", "Regla 2: par más alejado")]:
        suyas = [f for f in filas if f["regla"] == regla]
        x = [float(f["umbral"]) for f in suyas]
        for tipo, nombre, color in TIPOS:
            columna = "falsas_alarmas" if tipo == "normal" else "detecta_" + tipo
            etiqueta = "Normal (falsas alarmas)" if tipo == "normal" else nombre
            ax.plot(x, [float(f[columna]) for f in suyas], color=color, label=etiqueta)
        ax.axhline(0.05, color=GRIS, linestyle=(0, (6, 4)), linewidth=1.5)
        ax.yaxis.set_major_formatter(PercentFormatter(1, decimals=0))
        ax.set_xlim(left=0)
        ax.set_ylim(0, 1.02)
        preparar(ax, titulo, "Umbral (saltos)", "Cestas que dan la alerta" if regla == "media" else "")
    ejes[0].text(0.2, 0.065, "Límite: 5 % de falsas alarmas", color=GRIS, fontsize=9)
    ejes[1].legend(frameon=False, fontsize=10, loc="upper left", bbox_to_anchor=(1, 1))
    guardar(fig, "4_umbrales.png")


def grafica_categorias():
    tramos = [(4, 10), (11, 100), (101, 1000), (1001, 10000), (10001, None)]
    normales = [f for f in leer("cestas.csv") if f["tipo"] == "normal"]
    nombres, medias = [], []
    for desde, hasta in tramos:
        valores = [float(f["media"]) for f in normales
                   if int(f["tam_categoria"]) >= desde and (hasta is None or int(f["tam_categoria"]) <= hasta)]
        if valores:
            rango = f"{miles(desde)}–{miles(hasta)}" if hasta else f"más de {miles(desde - 1)}"
            nombres.append(f"{rango}\n({len(valores)} cestas)")
            medias.append(sum(valores) / len(valores))
    fig, ax = plt.subplots(figsize=(8, 4.5))
    barras = ax.bar(nombres, medias, color=AZUL, width=0.35)
    ax.bar_label(barras, [f"{m:.1f}".replace(".", ",") for m in medias], padding=3)
    preparar(ax, "Cestas normales según el tamaño de su categoría",
             "Productos en la categoría", "Distancia media (saltos)")
    guardar(fig, "5_categorias.png")


os.makedirs(SALIDA, exist_ok=True)
grafica_saltos()
grafica_comparacion()
grafica_cestas()
grafica_umbrales()
grafica_categorias()
