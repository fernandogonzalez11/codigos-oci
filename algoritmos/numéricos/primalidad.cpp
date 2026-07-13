#include <bits/stdc++.h>
using namespace std;

// Obtiene si un número x es primo
// Tiempo: O(sqrt(n))
// Espacio: O(1)
bool esPrimo(int x) {
    if (x % 2 == 0) return false;
    for (int i = 3; i * i <= x; i += 2)
        if (x % i == 0) return false;
    return true;
}

/////////////////////////////////////// pruebas
int main() {
    assert(esPrimo(1000000007) == true);
    assert(esPrimo(10000007) == false);
}