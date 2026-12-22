#ifndef CESTAS_H
#define CESTAS_H

#include <random>
#include <string>
#include <vector>

#include "grafo.h"
#include "recorridos.h"

using namespace std;

// mt19937 da la misma secuencia en cualquier compilador: resultados reproducibles.
class Azar {
public:
    explicit Azar(unsigned semilla) : gen(semilla) {}
    int menorQue(int n) { return (int)(gen() % (unsigned)n); }
private:
    mt19937 gen;
};

class Categorias {
public:
    bool cargar(const string& fichero, const Grafo& g);
    int numCategorias() const { return (int)productos.size(); }
    const vector<int>& deCategoria(int c) const { return productos[c]; }
    const vector<int>& deProducto(int v) const { return categorias[v]; }
private:
    vector<vector<int>> productos;
    vector<vector<int>> categorias;
};

enum TipoCesta { NORMAL, AZAR, SUPERVENTAS, MIXTA, NUM_TIPOS };
const char* nombreTipo(int tipo);

struct Cesta {
    TipoCesta tipo;
    vector<int> productos;
    int tamCategoria = 0;
    double media = 0;
    int maxima = 0;
};

class GeneradorCestas {
public:
    GeneradorCestas(const Grafo& g, const Categorias& c, int tam, unsigned semilla);
    Cesta generar(TipoCesta tipo);
private:
    const Grafo& g;
    const Categorias& cat;
    int tam;
    Azar azar;
    vector<int> superventas;

    void completar(Cesta& c, const vector<int>& origen, size_t hasta);
    void completarConTodos(Cesta& c, size_t hasta);
    const vector<int>& elegirCategoria();
};

void medir(Cesta& c, Buscador& b);

#endif
