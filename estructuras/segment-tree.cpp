#include <bits/stdc++.h>

using namespace std;

// hay 2 versiones de cómo trabajar un segment tree
// estas versiones no se pueden usar al mismo tiempo

/* VERSIÓN 1: actualizar elementos puntuales, consultar rangos */
/* Point Update, Range Query (PURQ)*/
struct SegmentTreePURQ {
    int n;
    vector<int> tree;

    SegmentTreePURQ(vector<int> &data) {
        n = data.size();
        tree.resize(2 * n);

        crear(data);
    }

    inline int operar(int a, int b) {
        // puede ser otra operación: min, max, gcd, suma, producto, ...
        // la condición es que esa operación sea asociativa: a+(b+c) = (a+b)+c
        //
        // suma: return a + b;
        // min:  return min(a, b);
        // max:  return max(a, b);
        // gcd:  return gcd(a, b);
        return min(a, b);
    }

    inline int neutro() {
        // elemento neutro de la operación
        //
        // suma: 0
        // min:  INT_MAX
        // max:  INT_MIN
        // gcd: 0
        return INT_MAX;
    }

    void crear(vector<int> &data) {
        for (int i = 0; i < n; i++)
            tree[i + n] = data[i];

        for (int i = n - 1; i > 0; i--)
            tree[i] = operar(tree[i << 1], tree[i << 1 | 1]);
    }

    

    void actualizar(int i, int valor) {
        for (tree[i += n] = valor; i > 1; i >>= 1)
            tree[i >> 1] = operar(tree[i], tree[i ^ 1]);
    }

    // consulta el rango [l, r]
    int consulta(int l, int r) {
        int res = neutro();

        for (l += n, r += n + 1; l < r; l >>= 1, r >>= 1) {
            if (l & 1) res = operar(res, tree[l++]);
            if (r & 1) res = operar(res, tree[--r]);
        }

        return res;
    }
};

/* VERSIÓN 2: actualizar rangos, consultar elementos puntuales */
/* Range Update, Point Query (RUPQ) */
struct SegmentTreeRUPQ {
    int n;
    vector<int> tree;

    SegmentTreeRUPQ(int n) {
        this->n = n;
        tree.assign(2 * n, neutro());
    }

    inline int operar(int a, int b) {
        return a + b;
    }

    inline int neutro() {
        // elemento neutro de la operación
        // suma: 0
        // min:  INT_MAX
        // max:  INT_MIN
        // gcd:  0
        return 0;
    }

    // actualiza el rango [l, r]
    void actualizar(int l, int r, int valor) {
        for (l += n, r += n + 1; l < r; l >>= 1, r >>= 1) {
            if (l & 1) tree[l] = operar(tree[l], valor), l++;
            if (r & 1) --r, tree[r] = operar(tree[r], valor);
        }
    }

    int consultar(int p) {
        int res = neutro();

        for (p += n; p > 0; p >>= 1)
            res = operar(res, tree[p]);

        return res;
    }
};

int main() {
    // Point Update / Range Query
    vector<int> a = {5, 2, 8, 6, 1};
    SegmentTreePURQ st1(a);

    assert(st1.consulta(0, 4) == 1);
    assert(st1.consulta(1, 3) == 2);

    st1.actualizar(2, 0); // {5,2,0,6,1}

    assert(st1.consulta(0, 4) == 0);
    assert(st1.consulta(2, 2) == 0);

    // Range Update / Point Query (using sum)
    SegmentTreeRUPQ st2(5);

    st2.actualizar(1, 3, 10);
    // [0,10,10,10,0]

    assert(st2.consultar(0) == 0);
    assert(st2.consultar(1) == 10);
    assert(st2.consultar(2) == 10);
    assert(st2.consultar(3) == 10);
    assert(st2.consultar(4) == 0);

    st2.actualizar(2, 4, 5);
    // [0,10,15,15,5]

    assert(st2.consultar(2) == 15);
    assert(st2.consultar(3) == 15);
    assert(st2.consultar(4) == 5);
}