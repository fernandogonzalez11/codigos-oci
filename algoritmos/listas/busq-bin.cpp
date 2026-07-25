#include <algorithm>
#include <bits/stdc++.h>
#include <vector>
using namespace std;

bool ok(int x) {
    return x >= 3;
}

// Dada una lista de elementos x_i, encontrar el primer elemento
// que cumple la proposición ok(x)
// O(log n)
int binsearch(vector<int> lista) {
    int l = 0, r = lista.size()-1;

    if (ok(lista[l])) return l;
    if (!ok(lista[r])) return -1;

    while (r - l > 1) {
        int m = (r-l)/2 + l;
        if (ok(lista[m])) r = m;
        else l = m;
    }

    return r;
}

// O(log n)
int binsearchfunc() {
    int l = 0, r = 1;
    while (!ok(r)) r *= 2;

    if (ok(l)) return l;

    while (r - l > 1) {
        int m = (r-l)/2 + l;
        if (ok(m)) r = m;
        else l = m;
    }

    return r;
}

/////////////////////////////////////// pruebas
int main() {
    
}