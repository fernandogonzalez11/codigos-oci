#include <bits/stdc++.h>

using namespace std;

struct SegmentTree {
    int n;
    vector<int> tree;

    SegmentTree(vector<int> &data) {
        n = data.size();
        tree.resize(2 * n);

        crear(data, 0, 0, n-1);
        // for (int i=0; i<4*n; i++) cout<<tree[i]<<" "; 
    }

    inline int operar(int a, int b) {
        // puede ser otra operación: min, max, gcd, suma, producto, ...
        // la condición es que esa operación sea asociativa: a+(b+c) = (a+b)+c
        return min(a,b);
    }

    int crear(vector<int> &data, int idx, int l, int r) {
        if (l == r) return tree[idx] = data[l];

        int left = crear(data, 2*idx+1, l, (l+r)/2);
        int right = crear(data, 2*idx+2, (l+r)/2+1, r);

        return tree[idx] = operar(left, right);
    }

    int consulta(int l, int r) {
        return _query_aux(l, r, 0, 0, n-1);
    }

    int _query_aux(int L, int R, int idx, int l, int r) {
        cout << L << " " << R << " " << l << " " << r << "\n";

        if (l == L && r == R) return tree.at(idx);

        int segl[] = {l, (l+r)/2}, segr[] = {(l+r)/2+1, r};
        
        bool go_left = !(segl[0] > segl[1] || segl[1] < L),
             go_right = !(segr[0] > segr[1] || segr[0] > R);

        if (go_left && go_right)
            return operar(
                _query_aux(L, segl[1], 2*idx+1, segl[0], segl[1]),
                _query_aux(segr[0], R, 2*idx+2, segr[0], segr[1])
            );
        else if (go_left)
            return _query_aux(L, R, 2*idx+1, segl[0], segl[1]);
        else if (go_right)
            return _query_aux(L, R, 2*idx+2, segr[0], segr[1]);
        else {
            cout << "oops\n";
            return -1;
        }
    }
};

int main() {
    vector<int> a = {-1,4,2,6,3};
    SegmentTree t = SegmentTree(a);

    cout << t.consulta(1,3);
}