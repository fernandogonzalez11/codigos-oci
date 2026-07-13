#include <bits/stdc++.h>
using namespace std;

// Obtiene el máximo común divisor entre a y b
// Tiempo: O(log n)
// Espacio: O(1)
int gcd(int a, int b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}


/////////////////////////////////////// pruebas
int main() {
    assert(gcd(15, 7) == 1);
    assert(gcd(72,21) == 3);
}