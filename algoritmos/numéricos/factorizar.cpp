#include <bits/stdc++.h>
using namespace std;

// Factoriza un número
// Tiempo: O(sqrt(n))
// Espacio: ~ O(1)
vector<int> factorizar(int x) {
    vector<int> factor;
    for (int d = 2; d * d <= x; d++) {
        while (x % d == 0) {
            factor.push_back(d);
            x /= d;
        }
    }
    if (x > 1) factor.push_back(x);
    sort(factor.begin(), factor.end());
    return factor;
}


/////////////////////////////////////// pruebas
int main() {
    vector<int> factor = factorizar(1007);
    assert(factor[0] == 19 && factor[1] == 53);
}