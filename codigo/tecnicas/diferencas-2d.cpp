// Diferenças 2D
// custo: O(1) por update, O(n * m) no fim
// uso: Somar x em vários retângulos e ler a matriz no fim.
#include "../base.h"

// >>>
struct Dif2D {
    int n, m;
    vector<vector<ll>> d;
    Dif2D(int n, int m) : n(n), m(m), d(n + 1, vector<ll>(m + 1, 0)) {}
    void soma(int r1, int c1, int r2, int c2, ll x) {  // cantos inclusivos
        d[r1][c1] += x;         d[r1][c2 + 1] -= x;
        d[r2 + 1][c1] -= x;     d[r2 + 1][c2 + 1] += x;
    }
    vector<vector<ll>> fecha() {  // prefixo 2D das diferenças
        vector<vector<ll>> a(n, vector<ll>(m));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                a[i][j] = d[i][j] + (i ? a[i - 1][j] : 0) + (j ? a[i][j - 1] : 0)
                        - (i && j ? a[i - 1][j - 1] : 0);
        return a;
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    Dif2D d(7, 9);
    vector<vector<ll>> b(7, vector<ll>(9, 0));
    for (int t = 0; t < 60; t++) {
        int r1 = (int)sorteia(0, 6), r2 = (int)sorteia(r1, 6), c1 = (int)sorteia(0, 8),
            c2 = (int)sorteia(c1, 8);
        ll x = sorteia(-4, 4);
        d.soma(r1, c1, r2, c2, x);
        for (int i = r1; i <= r2; i++)
            for (int j = c1; j <= c2; j++)
                b[i][j] += x;
    }
    CHECA(d.fecha() == b);
}
#endif
