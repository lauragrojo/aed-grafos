#include "cestas.h"

#include <algorithm>
#include <fstream>
#include <sstream>

using namespace std;

bool Categorias::cargar(const string& fichero, const Grafo& g) {
    ifstream f(fichero);
    if (!f) return false;
    productos.clear();
    categorias.assign(g.numVertices(), {});
    string linea;
    while (getline(f, linea)) {
        istringstream campos(linea);
        vector<int> grupo;
        int id;
        while (campos >> id) {
            int v = g.indice(id);
            if (v != -1) grupo.push_back(v);
        }
        if (grupo.empty()) continue;
        for (int v : grupo) categorias[v].push_back((int)productos.size());
        productos.push_back(grupo);
    }
    return true;
}

const char* nombreTipo(int tipo) {
    static const char* nombres[] = {"normal", "azar", "superventas", "mixta"};
    return nombres[tipo];
}

GeneradorCestas::GeneradorCestas(const Grafo& grafo, const Categorias& c, int t, unsigned semilla)
    : g(grafo), cat(c), tam(t), azar(semilla) {
    vector<int> orden(g.numVertices());
    for (int v = 0; v < g.numVertices(); v++) orden[v] = v;
    sort(orden.begin(), orden.end(), [&](int a, int b) {
        if (g.grado(a) != g.grado(b)) return g.grado(a) > g.grado(b);
        return a < b;
    });
    size_t cuantos = max((size_t)tam, orden.size() / 100);
    superventas.assign(orden.begin(), orden.begin() + cuantos);
}

static bool contiene(const vector<int>& v, int x) {
    return find(v.begin(), v.end(), x) != v.end();
}

void GeneradorCestas::completar(Cesta& c, const vector<int>& origen, size_t hasta) {
    while (c.productos.size() < hasta) {
        int v = origen[azar.menorQue((int)origen.size())];
        if (!contiene(c.productos, v)) c.productos.push_back(v);
    }
}

void GeneradorCestas::completarConTodos(Cesta& c, size_t hasta) {
    while (c.productos.size() < hasta) {
        int v = azar.menorQue(g.numVertices());
        if (!contiene(c.productos, v)) c.productos.push_back(v);
    }
}

const vector<int>& GeneradorCestas::elegirCategoria() {
    while (true) {
        const vector<int>& suyas = cat.deProducto(azar.menorQue(g.numVertices()));
        if (suyas.empty()) continue;
        const vector<int>& elegida = cat.deCategoria(suyas[azar.menorQue((int)suyas.size())]);
        if ((int)elegida.size() >= tam) return elegida;
    }
}

Cesta GeneradorCestas::generar(TipoCesta tipo) {
    Cesta c;
    c.tipo = tipo;
    if (tipo == AZAR) {
        completarConTodos(c, tam);
    } else if (tipo == SUPERVENTAS) {
        completar(c, superventas, tam);
    } else {
        const vector<int>& categoria = elegirCategoria();
        c.tamCategoria = (int)categoria.size();
        completar(c, categoria, tipo == MIXTA ? tam - 1 : tam);
        completarConTodos(c, tam);
    }
    return c;
}

void medir(Cesta& c, Buscador& b) {
    int suma = 0, pares = 0;
    c.maxima = 0;
    for (size_t i = 0; i < c.productos.size(); i++) {
        for (size_t j = i + 1; j < c.productos.size(); j++) {
            int d = b.distanciaBidireccional(c.productos[i], c.productos[j]);
            suma += d;
            c.maxima = max(c.maxima, d);
            pares++;
        }
    }
    c.media = (double)suma / pares;
}
