#include <bits/stdc++.h>

using namespace std;

struct SegmentTree {
    int n;
    vector<int> tree;

    SegmentTree(vector<int> &data) {
        n = data.size();
        tree.resize(2 * n);

        crear(data, 0, 0, n-1);
    }

    inline int operar(int a, int b) {
        // puede ser otra operación: min, max, gcd, suma, producto, ...
        // la condición es que esa operación sea asociativa: a+(b+c) = (a+b)+c
        return min(a,b);
    }

    void crear(vector<int> &data, int idx, int l, int r) {
        for (int i = n - 1; i > 0; i--)
            tree[i] = tree[i<<1] + tree[i<<1|1];
    }

    int consulta(int l, int r) {
        int res = 0;
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l&1) res = operar(res, tree[l++]);
            if (r&1) res = operar(res, tree[--r]);
        }
        return res;
    }

    void actualizar(int i, int valor) {
        for (tree[i += n] = valor; i > 1; i >>= 1)
            tree[i>>1] = operar(tree[i], tree[i^1]);
    }
};

int main() {
    vector<int> a = {-1,4,2,6,3};
    SegmentTree t = SegmentTree(a);

    cout << t.consulta(1,3);
}