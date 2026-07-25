#include <algorithm>
#include <bits/stdc++.h>
#include <vector>
using namespace std;



/////////////////////////////////////// pruebas
int main() {
    vector<int> l = {12, 26, 17, 46, 8, 47, 30, 40, 5, 38, 23, 33, 49, 20, 30, 44, 2, 12, 40, 27};
    
    // vector<int> pref(4, 5);
    // pref.push_back(6);

    vector<int> pref(l.size());
    pref[0] = l[0];
    for (int i = 1; i < l.size(); i++) pref[i] = pref[i-1] + l[i];

    for (int x : pref) cout << x << " ";
    cout << "\n";

    // suma del índice a al b
    int a = 0, b = 7;
    cout << pref[b] - (a==0 ? 0 : pref[a-1]) << "\n";

    vector<int> dif(l.size());
    dif[0] = l[0];
    for (int i = 1; i < l.size(); i++) dif[i] = l[i] - l[i-1];
}