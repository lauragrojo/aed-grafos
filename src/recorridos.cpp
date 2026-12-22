#include "recorridos.h"

#include <queue>

using namespace std;

// Traduccion de bpa(v), diapositiva 34 del Tema 4. En lugar de "visitado",
// marca[y] guarda la distancia desde v (-1 = no visitado).
vector<int> bfs(const Grafo& g, int v) {
    vector<int> marca(g.numVertices(), SIN_VISITAR);
    queue<int> C;

    marca[v] = 0;
    C.push(v);
    while (!C.empty()) {
        int x = C.front();
        C.pop();
        for (int y : g.vecinos(x)) {
            if (marca[y] == SIN_VISITAR) {
                marca[y] = marca[x] + 1;
                C.push(y);
            }
        }
    }
    return marca;
}

Buscador::Buscador(const Grafo& grafo)
    : g(grafo),
      distA(grafo.numVertices(), SIN_VISITAR),
      distB(grafo.numVertices(), SIN_VISITAR) {}

// Solo se reinician las posiciones visitadas, no las n del vector.
void Buscador::limpiar() {
    ultimosVisitados = (int)(colaA.size() + colaB.size());
    for (int v : colaA) distA[v] = SIN_VISITAR;
    for (int v : colaB) distB[v] = SIN_VISITAR;
    colaA.clear();
    colaB.clear();
}

int Buscador::alcanzables(int origen, int k) {
    distA[origen] = 0;
    colaA.push_back(origen);
    for (size_t i = 0; i < colaA.size(); i++) {
        int v = colaA[i];
        if (distA[v] == k) break;
        for (int w : g.vecinos(v)) {
            if (distA[w] == SIN_VISITAR) {
                distA[w] = distA[v] + 1;
                colaA.push_back(w);
            }
        }
    }
    int total = (int)colaA.size() - 1;
    limpiar();
    return total;
}

int Buscador::distanciaBFS(int a, int b) {
    if (a == b) { ultimosVisitados = 1; return 0; }
    int resultado = SIN_VISITAR;
    distA[a] = 0;
    colaA.push_back(a);
    for (size_t i = 0; i < colaA.size() && resultado == SIN_VISITAR; i++) {
        int v = colaA[i];
        for (int w : g.vecinos(v)) {
            if (distA[w] != SIN_VISITAR) continue;
            distA[w] = distA[v] + 1;
            colaA.push_back(w);
            if (w == b) { resultado = distA[w]; break; }
        }
    }
    limpiar();
    return resultado;
}

int Buscador::distanciaBidireccional(int a, int b) {
    if (a == b) { ultimosVisitados = 1; return 0; }
    int resultado = SIN_VISITAR;
    distA[a] = 0;
    distB[b] = 0;
    colaA.push_back(a);
    colaB.push_back(b);
    size_t iniA = 0, iniB = 0;

    while (resultado == SIN_VISITAR && iniA < colaA.size() && iniB < colaB.size()) {
        bool turnoA = colaA.size() - iniA <= colaB.size() - iniB;
        vector<int>& dist  = turnoA ? distA : distB;
        vector<int>& otra  = turnoA ? distB : distA;
        vector<int>& cola  = turnoA ? colaA : colaB;
        size_t& ini             = turnoA ? iniA  : iniB;

        size_t fin = cola.size();
        for (; ini < fin && resultado == SIN_VISITAR; ini++) {
            int v = cola[ini];
            for (int w : g.vecinos(v)) {
                if (otra[w] != SIN_VISITAR) {
                    // Primer contacto entre los dos recorridos: es la distancia minima.
                    resultado = dist[v] + 1 + otra[w];
                    break;
                }
                if (dist[w] == SIN_VISITAR) {
                    dist[w] = dist[v] + 1;
                    cola.push_back(w);
                }
            }
        }
    }
    limpiar();
    return resultado;
}
