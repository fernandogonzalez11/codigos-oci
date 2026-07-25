#include <bits/stdc++.h>
using namespace std;

// Realiza un recorrido de anchura en un grafo
// Tiempo: O(V + E)
// Espacio: O(V)
void bfs(vector<vector<int>> grafo, int inicio) {
    int n = grafo.size();

    queue<int> q;
    vector<bool> vis(n, false);

    q.push(inicio);
    vis[inicio] = true;

    while (!q.empty()) {
        int nodo = q.front();
        q.pop();

        /* hacer algo aquí con el nodo */

        for (int vecino : grafo[nodo]) {
            if (vis[vecino]) continue;

            vis[vecino] = true;
            q.push(vecino);
        }
    }
}