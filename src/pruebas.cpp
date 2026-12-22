#include <iostream>

#include "cestas.h"
#include "grafo.h"
#include "recorridos.h"

using namespace std;

int fallos = 0;
void comprobar(bool ok, const char* que) {
    cout << (ok ? "[bien]  " : "[FALLO] ") << que << endl;
    if (!ok) fallos++;
}

int main() {
    Grafo g(7);
    g.insertarArista(0, 1); g.insertarArista(1, 2); g.insertarArista(2, 3);
    g.insertarArista(3, 4); g.insertarArista(0, 5); g.insertarArista(5, 4);
    Buscador b(g);
    comprobar(bfs(g, 0) == vector<int>({0, 1, 2, 3, 2, 1, -1}), "BFS completo en grafo pequeno");
    comprobar(b.distanciaBFS(0, 4) == 2 && b.distanciaBidireccional(0, 4) == 2, "se elige el camino corto");
    comprobar(b.distanciaBFS(0, 6) == -1 && b.distanciaBidireccional(0, 6) == -1, "vertice inalcanzable");
    comprobar(b.distanciaBidireccional(3, 3) == 0, "distancia de un vertice a si mismo");
    comprobar(b.alcanzables(0, 1) == 2 && b.alcanzables(0, 2) == 4 && b.alcanzables(0, 9) == 5, "BFS limitado por niveles");

    Azar azar(1);
    bool distancias = true, niveles = true;
    for (int r = 0; r < 60; r++) {
        int n = 50 + azar.menorQue(150);
        Grafo h(n);
        for (int i = 0; i < n + r * 3; i++) {
            int x = azar.menorQue(n), y = azar.menorQue(n);
            if (x != y) h.insertarArista(x, y);
        }
        Buscador bh(h);
        for (int o = 0; o < n; o += 7) {
            vector<int> d = bfs(h, o);
            for (int v = 0; v < n; v++)
                if (bh.distanciaBFS(o, v) != d[v] || bh.distanciaBidireccional(o, v) != d[v]) distancias = false;
            for (int k = 1; k <= 6; k++) {
                int esperado = 0;
                for (int x : d) if (x > 0 && x <= k) esperado++;
                if (bh.alcanzables(o, k) != esperado) niveles = false;
            }
        }
    }
    comprobar(distancias, "BFS y bidireccional coinciden en 60 grafos aleatorios");
    comprobar(niveles, "BFS limitado coincide en 60 grafos aleatorios");
    cout << (fallos ? "Hay fallos" : "Todo correcto") << endl;
    return fallos ? 1 : 0;
}
