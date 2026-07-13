#include <bits/stdc++.h>
using namespace std;

// Obtiene a^e
// Tiempo: O(log n)
// Espacio: O(1)
int binexp(int a, int e) {
    if (e == 0) return 1;

    int res = binexp(a, e / 2);
    res = res * res;
    if (e % 2) res = res * a;
    return res;
}

// Obtiene a^e mod m
// Tiempo: O(log n)
// Espacio: O(1)
int binexpmod(int a, int e, int m) {
    if (e == 0) return 1;

    int res = binexp(a, e / 2);
    res = (res * res) % m;
    if (e % 2) res = (res * a) % m;
    return res;
}

// Obtiene el inverso multiplicativo entre a y b según el teorema de Fermat
// (no creo que ocupen esto pero es divertido)
// Tiempo: O(log n)
// Espacio: O(1)
int inverso(int x, int p) {
    return binexpmod(x, p-1 - 1, p);
}


/////////////////////////////////////// pruebas
int main() {
    assert(binexp(3, 13) == 1594323);
    assert(binexpmod(3, 13, 7) == 3);
    assert(inverso(3, 7) * 3 % 7 == 1);
}