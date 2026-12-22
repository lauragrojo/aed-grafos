# Cestas sospechosas en la red de co-compra de Amazon

Proyecto didáctico pequeño: descarga la red de productos comprados juntos en Amazon (SNAP) y usa BFS, implementado en C++, para estudiar si la distancia entre productos sirve para detectar cestas de la compra sospechosas. Actividad del tema 4 (Grafos) de AED1.

La red es un grafo no dirigido y sin pesos. Cada vértice representa un producto y cada arista une dos productos que se compran juntos con frecuencia, así que la distancia entre dos productos es el número mínimo de saltos y se calcula con BFS. La clase `Grafo` guarda las aristas en listas de adyacencia.

El dataset no contiene compras, clientes ni pagos: **las cestas son simuladas**, y que el fraude reúna productos dispersos es una suposición de partida.

## Requisitos

- Linux, macOS o WSL con `g++` (C++17) y `make`.
- Python 3 con `matplotlib`.
- Conexión a Internet para descargar los datos de SNAP.

## Instalación

En Ubuntu o WSL:

```bash
sudo apt install g++ make python3-matplotlib
```

En Fedora:

```bash
sudo dnf install gcc-c++ make python3-matplotlib
```

Desde la carpeta del proyecto, compila y comprueba los algoritmos en grafos de prueba:

```bash
make
make test
```

## Descargar los datos

```bash
make datos
```

Esto ejecuta `scripts/descargar.py`, que descarga y descomprime en `data/` el grafo y las categorías de producto. Los datos no se incluyen en Git porque ocupan espacio y pueden regenerarse.

Si la descarga falla, baja con el navegador estos dos ficheros de <https://snap.stanford.edu/data/com-Amazon.html>, guárdalos en `data/` sin descomprimir y repite `make datos`:

- `com-amazon.ungraph.txt.gz`: el grafo.
- `com-amazon.all.dedup.cmty.txt.gz`: las categorías de producto.

## Ejecutar los experimentos

```bash
make experimentos
```

El programa escribe los CSV y un resumen en `resultados/`. Los experimentos usan muestras aleatorias con semilla fija (2026), así que los CSV salen siempre iguales; solo cambian los tiempos en milisegundos que se muestran por pantalla. Para probar otra semilla:

```bash
./cestas data/com-amazon.ungraph.txt data/com-amazon.all.dedup.cmty.txt 7
```

1. **Saltos entre productos.** BFS completo desde 1.000 productos, en Amazon y en una red aleatoria con los mismos vértices y aristas. También cuenta los productos a 1, 2, 3 y 5 saltos con el BFS limitado (`saltos.csv`, `alcance.csv`).
2. **BFS frente a bidireccional.** Los dos buscan la distancia de 1.000 parejas; se comprueba que coinciden y se compara cuántos vértices visitan (`comparacion.csv`).
3. **Cestas.** 1.000 cestas de 4 productos de cada tipo. Salta la alerta si la distancia supera un umbral, con dos reglas: distancia media de la cesta o distancia del par más alejado (`cestas.csv`, `umbrales.csv`).

| Tipo de cesta | Cómo se genera |
|---|---|
| Normal | 4 productos de la misma categoría |
| Al azar | 4 productos cualesquiera |
| Superventas | 4 productos del 1 % con más conexiones |
| Mixta | 3 de la misma categoría y 1 cualquiera |

Las categorías de SNAP son componentes conexas, así que sus productos ya tienden a estar cerca. Por eso se analiza también el tamaño de la categoría.

## Ver las gráficas

```bash
make graficas
```

Crea las imágenes en `graficas/` a partir de los CSV.

## Estructura

- `src/grafo.cpp`, `src/grafo.h`: clase `Grafo`, listas de adyacencia, lectura y renumeración.
- `src/recorridos.cpp`, `src/recorridos.h`: BFS, BFS limitado por niveles y BFS bidireccional.
- `src/cestas.cpp`, `src/cestas.h`: categorías, generación de cestas y cálculo de su dispersión.
- `src/main.cpp`: los tres experimentos.
- `src/pruebas.cpp`: pruebas de los algoritmos.
- `scripts/descargar.py`: descarga y descompresión de los datos.
- `scripts/graficas.py`: gráficas a partir de los CSV.
- `resultados/`, `graficas/`: CSV y gráficas de una ejecución (Fedora Workstation, semilla 2026).
- `Makefile`: compilación y tareas habituales.

## Datos

J. Yang y J. Leskovec, *Defining and Evaluating Network Communities based on Ground-truth*, ICDM 2012. Publicados en SNAP (Universidad de Stanford).
