#include <bits/stdc++.h>
using namespace std;

// Determina el orden topológico de un grafo usando el algoritmo de Kahn
// Nota: el grafo debe ser dirigido y sin ciclos
// Tiempo: O(V + E)
// Espacio: O(V)
vector<int> topsort(vector<vector<int>> grafo) {
    int n = grafo.size();
    vector<int> indegrees(n, 0);

    for (vector<int> vecinos : grafo) {
        for (int vecino : vecinos) {
            indegrees[vecino]++;
        }
    }

    vector<int> orden;

    // también se puede usar stack para obtener un ordenamiento distinto que sirve
    queue<int> q;
    for (int i = 0; i < n; i++) {
        if (indegrees[i] == 0) q.push(i);
    }

    while (!q.empty()) {
        int nodo = q.front();
        q.pop();
        orden.push_back(nodo);

        for (int vecino : grafo[nodo]) {
            if (--indegrees[vecino] == 0) q.push(vecino);
        }
    }

    return orden;
}


/////////////////////////////////////// pruebas
int main() {
    vector<vector<int>> g1 = {
        {1, 2},
        {3},
        {3, 4},
        {5},
        {5},
        {}
    };

    vector<int> orden = topsort(g1);
    vector<int> ordenout = {0,1,2,3,4,5};
    assert(orden == ordenout);
}