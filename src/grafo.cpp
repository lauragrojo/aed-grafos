#include "grafo.h"

#include <fstream>
#include <sstream>

using namespace std;

Grafo::Grafo(int n) : ady(n), ids(n) {
    for (int v = 0; v < n; v++) {
        ids[v] = v;
        indices[v] = v;
    }
}

int Grafo::indiceOCrear(int id) {
    auto it = indices.find(id);
    if (it != indices.end()) return it->second;
    int nuevo = (int)ady.size();
    indices[id] = nuevo;
    ids.push_back(id);
    ady.push_back({});
    return nuevo;
}

int Grafo::indice(int id) const {
    auto it = indices.find(id);
    return it == indices.end() ? -1 : it->second;
}

void Grafo::insertarArista(int a, int b) {
    ady[a].push_back(b);
    ady[b].push_back(a);
    aristas++;
}

bool Grafo::cargar(const string& fichero) {
    ifstream f(fichero);
    if (!f) return false;
    *this = Grafo(0);
    string linea;
    while (getline(f, linea)) {
        if (linea.empty() || linea[0] == '#') continue;
        istringstream campos(linea);
        int a, b;
        if (!(campos >> a >> b)) continue;
        int ia = indiceOCrear(a);
        int ib = indiceOCrear(b);
        insertarArista(ia, ib);
    }
    return true;
}
