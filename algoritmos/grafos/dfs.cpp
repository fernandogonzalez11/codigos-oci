#include <bits/stdc++.h>
using namespace std;

// Realiza un recorrido de profundidad en un grafo
// Tiempo: O(V + E)
// Espacio: O(V)
void dfs(vector<vector<int>> grafo, int inicio) {
    int n = grafo.size();

    stack<int> s;
    vector<bool> vis(n, false);

    s.push(inicio);
    vis[inicio] = true;

    while (!s.empty()) {
        int nodo = s.top();
        s.pop();

        /* hacer algo aquí con el nodo */

        for (int vecino : grafo[nodo]) {
            if (vis[vecino]) continue;

            vis[vecino] = true;
            s.push(vecino);
        }
    }
}


void dfs_recursivo(vector<vector<int>> grafo, int inicio) {
    int n = grafo.size();
    vector<bool> vis(n, false);

    function<void(int)> dfs_helper = [&](int nodo) {
            for (int vecino : grafo[nodo]) {
                if (vis[vecino]) continue;

                vis[vecino] = true;
                dfs_helper(vecino);
            }
    };
    
    vis[inicio] = true;
    dfs_helper(inicio);
}


// Espacio: O(V)
void ciclos(vector<vector<int>> grafo, int inicio) {
    int n = grafo.size();

    // nodo, padre
    stack<int> s;
    vector<bool> vis(n, false);
    vector<int> padre(n);

    s.push(inicio);
    vis[inicio] = true;
    padre[inicio] = -1;

    while (!s.empty()) {
        int nodo = s.top();
        s.pop();

        /* hacer algo aquí con el nodo */

        for (int vecino : grafo[nodo]) {
            if (vis[vecino]) {
                if (vecino == padre[nodo]) continue;

                /* si no es el padre, encontramos un ciclo */
                /* hacer algo con esa detección */
                vector<int> ciclo;
                int act = vecino;
                while (act != -1) {
                    ciclo.push_back(act);
                    act = padre[act];
                }

                return;
            }

            vis[vecino] = true;
            s.push(vecino);
            padre[vecino] = nodo;
        }
    }
}


int dfs_compconexas(vector<vector<int>> grafo) {
    int n = grafo.size();

    stack<int> s;
    vector<bool> vis(n, false);

    int comps = 0;

    for (int inicio = 0; inicio < n; inicio++) {
        if (vis[inicio]) continue;
        
        vector<int> comp;

        s.push(inicio);
        vis[inicio] = true;

        while (!s.empty()) {
            int nodo = s.top();
            s.pop();

            /* hacer algo aquí con el nodo */
            comp.push_back(nodo);

            for (int vecino : grafo[nodo]) {
                if (vis[vecino]) continue;

                vis[vecino] = true;
                s.push(vecino);
            }
        }
        
        comps++;
    }

    return comps;
}