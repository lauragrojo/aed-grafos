#ifndef GRAFO_H
#define GRAFO_H

#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

class Grafo {
public:
    explicit Grafo(int n = 0);

    bool cargar(const string& fichero);

    void insertarArista(int a, int b);

    int numVertices() const { return (int)ady.size(); }
    long long numAristas() const { return aristas; }
    int grado(int v) const { return (int)ady[v].size(); }
    const vector<int>& vecinos(int v) const { return ady[v]; }

    int indice(int idOriginal) const;
    int idOriginal(int v) const { return ids[v]; }

private:
    vector<vector<int>> ady;
    vector<int> ids;
    unordered_map<int, int> indices;
    long long aristas = 0;

    int indiceOCrear(int idOriginal);
};

#endif
