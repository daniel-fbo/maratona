// Fenwick 2D
// custo: O(log n * log m)
// uso: Soma de retângulo com update de um ponto.
#include "../base.h"

// >>>
struct BIT2D {  // 1-indexado
    int n, m;
    vector<vector<ll>> t;
    BIT2D(int n, int m) : n(n), m(m), t(n + 1, vector<ll>(m + 1, 0)) {}
    void add(int i, int j, ll x) {
        for (int a = i; a <= n; a += a & -a)
            for (int b = j; b <= m; b += b & -b) t[a][b] += x;
    }
    ll sum(int i, int j) const {  // retângulo (1,1)..(i,j)
        ll s = 0;
        for (int a = i; a > 0; a -= a & -a)
            for (int b = j; b > 0; b -= b & -b) s += t[a][b];
        return s;
    }
    ll sum(int r1, int c1, int r2, int c2) const {
        return sum(r2, c2) - sum(r1 - 1, c2) - sum(r2, c1 - 1) + sum(r1 - 1, c1 - 1);
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    int n = 7, m = 9;
    BIT2D b(n, m);
    vector<vector<ll>> v(n + 1, vector<ll>(m + 1, 0));
    for (int t = 0; t < 800; t++) {
        int i = (int)sorteia(1, n), j = (int)sorteia(1, m);
        ll x = sorteia(-9, 9);
        b.add(i, j, x);
        v[i][j] += x;
        int r1 = (int)sorteia(1, n), r2 = (int)sorteia(r1, n), c1 = (int)sorteia(1, m),
            c2 = (int)sorteia(c1, m);
        ll s = 0;
        for (int a = r1; a <= r2; a++)
            for (int c = c1; c <= c2; c++)
                s += v[a][c];
        CHECA(b.sum(r1, c1, r2, c2) == s);
    }
}
#endif
