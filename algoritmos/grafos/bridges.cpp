#include <bits/stdc++.h>
using namespace std;

// Encuentra los puentes en un grafo
// puente: arista que, si se quita, hace que se separen una "isla" del grafo en dos
// Tiempo: O(V + E)
// Espacio: O(V)
vector<pair<int,int>> puentes(vector<vector<int>> grafo) {
    int n = grafo.size();

    int t = 0;

    vector<bool> vis(n, false);
    vector<int> tiempo(n, -1), menor(n, -1), padre(n, -1);
    vector<pair<int,int>> puentes;

    function<void(int)> dfs_helper = [&](int nodo) {
        tiempo[nodo] = menor[nodo] = t++;

        for (int vecino : grafo[nodo]) {
            if (vis[vecino]) {
                if (vecino == padre[nodo]) continue;
                // si no, es un back-edge
                menor[nodo] = min(menor[nodo], tiempo[vecino]);
                continue;
            }

            vis[vecino] = true;
            padre[vecino] = nodo;
            dfs_helper(vecino);

            menor[nodo] = min(menor[nodo], menor[vecino]);

            // finalmente revisar si (nodo, vecino) es un puente
            // menor[vecino] <= tiempo[nodo]        - back-edge
            // menor[vecino] >  tiempo[nodo]        - puente
            if (menor[vecino] > tiempo[nodo]) {
                /* es un puente */
                puentes.push_back({nodo, vecino});
            }
        }
    };
    
    for (int i = 0; i < n; i++) {
        if (vis[i]) continue;
        vis[i] = true;
        dfs_helper(i);
    }

    return puentes;
}

vector<int> puntos_articulacion(vector<vector<int>> grafo) {
    int n = grafo.size();

    int t = 0;

    vector<bool> vis(n, false);
    vector<int> tiempo(n, -1), menor(n, -1), padre(n, -1);
    vector<int> pts_articulacion;

    function<void(int)> dfs_helper = [&](int nodo) {
        tiempo[nodo] = menor[nodo] = t++;

        for (int vecino : grafo[nodo]) {
            if (vis[vecino]) {
                if (vecino == padre[nodo]) continue;
                // si no, es un back-edge
                menor[nodo] = min(menor[nodo], tiempo[vecino]);
                continue;
            }

            vis[vecino] = true;
            padre[vecino] = nodo;
            dfs_helper(vecino);

            menor[nodo] = min(menor[nodo], menor[vecino]);

            // finalmente revisar si nodo es un punto de articulación
            // menor[vecino] < tiempo[nodo]          - back-edge
            // menor[vecino] >=  tiempo[nodo]        - punto de articulación
            if (menor[vecino] >= tiempo[nodo]) {
                /* es un puente */
                pts_articulacion.push_back(nodo);
            }
        }
    };
    
    vis[0] = true;
    dfs_helper(0);

    return pts_articulacion;
}

int main() {
    vector<vector<int>> g = {
        {1},
        {0,2},
        {1,3},
        {2,0,4},
        {3}
    };

    vector<pair<int,int>> puentesl = puentes(g);

    for (auto [x,y] : puentesl) {
        cout << x << " " << y << "\n";
    }

    return 0;
}