#include <bits/stdc++.h>
using namespace std;

// Obtiene una lista tal que para un número x, diga si x es primo
// Tiempo: O(n log(log n))
// Espacio: O(n)
vector<bool> get_esprimo(int hasta) {
    vector<bool> esprimo(hasta+1, true);
    esprimo[0] = esprimo[1] = false; // inválidos
    for (int cnt = 2; cnt * cnt <= hasta; cnt++) {
        if (esprimo[cnt]) {
            for (int a = cnt * cnt; a <= hasta; a += cnt) {
                esprimo[a] = false;
            }
        }
    }

    return esprimo;
}

// Obtiene una lista tal que para un número x, diga un factor >1 de x (o 1 si es primo)
// Sirve para factorizar
// Tiempo: O(n log(log n))
// Espacio: O(n)
vector<int> get_factor(int hasta) {
    vector<int> factor(hasta+1, 1);
    for (int cnt = 2; cnt * cnt <= hasta; cnt++) {
        if (factor[cnt] == 1) {
            for (int a = cnt * cnt; a <= hasta; a += cnt) {
                factor[a] = cnt;
            }
        }
    }

    return factor;
}

// Factorizar con criba
// Tiempo: O(n log(log n)) al llamar a get_factor
//         O(log n) si la lista está precalculada
// Espacio: O(1)
vector<int> factorizar(int x) {
    vector<int> factor = get_factor(x);
    vector<int> factorx;
    int act = factor[x];
    while (act != 1) {
        factorx.push_back(act);
        x /= act;
        act = factor[x];
    }
    factorx.push_back(x);
    sort(factorx.begin(), factorx.end());
    return factorx;
}

// Obtiene una lista de primos hasta cierto número
// Tiempo: O(n log(log n))
// Espacio: O(n)
vector<int> get_primos(int hasta) {
    vector<bool> esprimo(hasta+1, true);
    vector<int> primos;
    esprimo[0] = esprimo[1] = false; // inválidos
    for (int cnt = 2; cnt <= hasta; cnt++) {
        if (esprimo[cnt]) {
            primos.push_back(cnt);
            for (int a = cnt * cnt; a <= hasta; a += cnt) {
                esprimo[a] = false;
            }
        }
    }

    return primos;
}


/////////////////////////////////////// pruebas
int main() {
    vector<bool> esprimo = get_esprimo(10000);
    assert(esprimo[2] == true);
    assert(esprimo[1007] == false);

    vector<int> factor = get_factor(10000);
    assert(factor[2] == 1);
    assert(factor[1007] == 19 || factor[1007] == 53);

    vector<int> factorx = factorizar(1007);
    assert(factorx[0] == 19 && factorx[1] == 53);

    vector<int> primos = get_primos(50);
    vector<int> primosout = {2,	3,5,7,11,13,17,19,23,29,31,37,41,43,47};
    assert(primos == primosout);
}