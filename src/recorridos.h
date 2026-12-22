#ifndef RECORRIDOS_H
#define RECORRIDOS_H

#include <vector>

#include "grafo.h"

using namespace std;

const int SIN_VISITAR = -1;

vector<int> bfs(const Grafo& g, int origen);

class Buscador {
public:
    explicit Buscador(const Grafo& g);

    int alcanzables(int origen, int k);

    int distanciaBFS(int a, int b);

    int distanciaBidireccional(int a, int b);

    int visitados() const { return ultimosVisitados; }

private:
    const Grafo& g;
    vector<int> distA, distB;
    vector<int> colaA, colaB;
    int ultimosVisitados = 0;

    void limpiar();
};

#endif
