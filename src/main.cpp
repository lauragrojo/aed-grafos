#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "cestas.h"
#include "grafo.h"
#include "recorridos.h"

using namespace std;

const string DIR = "resultados/";

const int NUM_ORIGENES = 1000;
const int NUM_PARES    = 1000;
const int NUM_CESTAS   = 1000;
const int TAM_CESTA    = 4;
const double MAX_FALSAS_ALARMAS = 0.05;

ofstream abrir(const string& nombre) {
    ofstream f(DIR + nombre);
    if (!f) {
        cerr << "No se puede escribir en " << DIR << nombre << endl;
        exit(1);
    }
    return f;
}

Grafo grafoAleatorio(int n, long long aristas, Azar& azar) {
    Grafo g(n);
    while (g.numAristas() < aristas) {
        int a = azar.menorQue(n), b = azar.menorQue(n);
        if (a == b) continue;
        const vector<int>& va = g.vecinos(a);
        if (find(va.begin(), va.end(), b) == va.end()) g.insertarArista(a, b);
    }
    return g;
}

void saltosEnRed(const Grafo& g, const string& red, Azar& azar, ofstream& csv) {
    vector<long long> cuenta;
    for (int i = 0; i < NUM_ORIGENES; i++) {
        for (int d : bfs(g, azar.menorQue(g.numVertices()))) {
            if (d <= 0) continue;
            if (d >= (int)cuenta.size()) cuenta.resize(d + 1, 0);
            cuenta[d]++;
        }
    }
    long long parejas = 0, suma = 0;
    for (size_t d = 1; d < cuenta.size(); d++) {
        parejas += cuenta[d];
        suma += (long long)d * cuenta[d];
    }
    long long acumulado = 0;
    int percentil90 = 0;
    for (size_t d = 1; d < cuenta.size(); d++) {
        acumulado += cuenta[d];
        if (percentil90 == 0 && acumulado >= 0.9 * parejas) percentil90 = (int)d;
        csv << red << ',' << d << ',' << cuenta[d] << ','
            << (double)cuenta[d] / parejas << ',' << (double)acumulado / parejas << '\n';
    }
    cout << "  " << red << ": distancia media " << (double)suma / parejas
         << ", el 90 % de parejas a " << percentil90 << " saltos o menos"
         << ", maxima observada " << cuenta.size() - 1 << endl;
}

void experimentoSaltos(const Grafo& g, unsigned semilla) {
    cout << "\n[1] Saltos entre productos (" << NUM_ORIGENES << " origenes)" << endl;
    ofstream csv = abrir("saltos.csv");
    csv << "red,saltos,parejas,fraccion,acumulada\n";
    Azar azar(semilla);
    saltosEnRed(g, "amazon", azar, csv);
    saltosEnRed(grafoAleatorio(g.numVertices(), g.numAristas(), azar), "aleatoria", azar, csv);

    ofstream csvK = abrir("alcance.csv");
    csvK << "k,media,mediana,maximo,porcentaje_catalogo\n";
    Buscador b(g);
    for (int k : {1, 2, 3, 5}) {
        Azar mismos(semilla);
        vector<int> alcance;
        long long suma = 0;
        for (int i = 0; i < NUM_ORIGENES; i++) {
            alcance.push_back(b.alcanzables(mismos.menorQue(g.numVertices()), k));
            suma += alcance.back();
        }
        sort(alcance.begin(), alcance.end());
        double media = (double)suma / NUM_ORIGENES;
        double porcentaje = 100.0 * media / (g.numVertices() - 1);
        csvK << k << ',' << media << ',' << alcance[NUM_ORIGENES / 2] << ','
             << alcance.back() << ',' << porcentaje << '\n';
        cout << "  a " << k << " saltos o menos: " << media
             << " productos de media (" << porcentaje << " % del catalogo)" << endl;
    }
}

void experimentoComparar(const Grafo& g, unsigned semilla) {
    cout << "\n[2] BFS frente a BFS bidireccional (" << NUM_PARES << " parejas)" << endl;
    ofstream csv = abrir("comparacion.csv");
    csv << "a,b,distancia,visitados_bfs,visitados_bidireccional\n";
    Azar azar(semilla);
    Buscador b(g);
    long long vis1 = 0, vis2 = 0;
    double t1 = 0, t2 = 0;
    using reloj = chrono::steady_clock;
    for (int i = 0; i < NUM_PARES; i++) {
        int x = azar.menorQue(g.numVertices()), y = azar.menorQue(g.numVertices());
        auto ini = reloj::now();
        int d1 = b.distanciaBFS(x, y);
        auto mitad = reloj::now();
        int n1 = b.visitados();
        auto ini2 = reloj::now();
        int d2 = b.distanciaBidireccional(x, y);
        auto fin = reloj::now();
        int n2 = b.visitados();
        if (d1 != d2) {
            cerr << "ERROR: los dos algoritmos no coinciden" << endl;
            exit(1);
        }
        t1 += chrono::duration<double, milli>(mitad - ini).count();
        t2 += chrono::duration<double, milli>(fin - ini2).count();
        vis1 += n1;
        vis2 += n2;
        csv << g.idOriginal(x) << ',' << g.idOriginal(y) << ',' << d1 << ',' << n1 << ',' << n2 << '\n';
    }
    cout << "  misma distancia en las " << NUM_PARES << " parejas" << endl;
    cout << "  BFS:           " << (double)vis1 / NUM_PARES << " visitados, " << t1 / NUM_PARES << " ms de media" << endl;
    cout << "  Bidireccional: " << (double)vis2 / NUM_PARES << " visitados, " << t2 / NUM_PARES << " ms de media" << endl;
}

double valor(const Cesta& c, bool usarMaxima) { return usarMaxima ? c.maxima : c.media; }

double fraccionAlertas(const vector<Cesta>& cestas, bool usarMaxima, double umbral) {
    int alertas = 0;
    for (const Cesta& c : cestas)
        if (valor(c, usarMaxima) > umbral) alertas++;
    return (double)alertas / cestas.size();
}

void experimentoCestas(const Grafo& g, const Categorias& cat, unsigned semilla) {
    cout << "\n[3] Cestas sospechosas (" << NUM_CESTAS << " de cada tipo, "
         << TAM_CESTA << " productos)" << endl;
    GeneradorCestas generador(g, cat, TAM_CESTA, semilla);
    Buscador b(g);
    vector<vector<Cesta>> cestas(NUM_TIPOS);

    ofstream csv = abrir("cestas.csv");
    csv << "tipo,media,maxima,tam_categoria,productos\n";
    for (int t = 0; t < NUM_TIPOS; t++) {
        double suma = 0;
        for (int i = 0; i < NUM_CESTAS; i++) {
            Cesta c = generador.generar((TipoCesta)t);
            medir(c, b);
            suma += c.media;
            csv << nombreTipo(t) << ',' << c.media << ',' << c.maxima << ',' << c.tamCategoria << ',';
            for (size_t j = 0; j < c.productos.size(); j++)
                csv << (j ? " " : "") << g.idOriginal(c.productos[j]);
            csv << '\n';
            cestas[t].push_back(c);
        }
        cout << "  " << nombreTipo(t) << ": distancia media " << suma / NUM_CESTAS << endl;
    }

    ofstream csvU = abrir("umbrales.csv");
    csvU << "regla,umbral,falsas_alarmas,detecta_azar,detecta_superventas,detecta_mixta\n";
    for (bool usarMaxima : {false, true}) {
        double tope = 0;
        for (const auto& grupo : cestas)
            for (const Cesta& c : grupo) tope = max(tope, valor(c, usarMaxima));
        string regla = usarMaxima ? "maxima" : "media";
        double elegido = -1;
        int divisiones = usarMaxima ? 1 : 4;
        for (int i = 0; i <= tope * divisiones + 1; i++) {
            double u = (double)i / divisiones;
            csvU << regla << ',' << u;
            for (int t = 0; t < NUM_TIPOS; t++)
                csvU << ',' << fraccionAlertas(cestas[t], usarMaxima, u);
            csvU << '\n';
            if (elegido < 0 && fraccionAlertas(cestas[NORMAL], usarMaxima, u) <= MAX_FALSAS_ALARMAS)
                elegido = u;
        }
        cout << "  Regla '" << regla << " > " << elegido << "': falsas alarmas "
             << 100 * fraccionAlertas(cestas[NORMAL], usarMaxima, elegido) << " %, detecta";
        for (int t = AZAR; t < NUM_TIPOS; t++)
            cout << ' ' << nombreTipo(t) << ' ' << 100 * fraccionAlertas(cestas[t], usarMaxima, elegido) << " %";
        cout << endl;
    }
}

int main(int argc, char** argv) {
    if (argc < 3 || argc > 4) {
        cerr << "Uso: " << argv[0] << " <grafo.txt> <categorias.txt> [semilla]" << endl;
        return 1;
    }
    unsigned semilla = argc == 4 ? (unsigned)atoi(argv[3]) : 2026;

    Grafo g;
    if (!g.cargar(argv[1])) { cerr << "No se puede abrir " << argv[1] << endl; return 1; }
    Categorias cat;
    if (!cat.cargar(argv[2], g)) { cerr << "No se puede abrir " << argv[2] << endl; return 1; }
    cout << "Productos: " << g.numVertices() << "  Relaciones: " << g.numAristas()
         << "  Categorias: " << cat.numCategorias() << "  Semilla: " << semilla << endl;

    experimentoSaltos(g, semilla);
    experimentoComparar(g, semilla);
    experimentoCestas(g, cat, semilla);
    cout << "\nResultados guardados en " << DIR << endl;
    return 0;
}
