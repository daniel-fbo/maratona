// Soma de prefixo 2D
// custo: O(n * m) para montar, O(1) por consulta
// uso: Soma de retângulos numa matriz que não muda.
#include "../base.h"

// >>>
// soma de retângulo em O(1): P[i][j] = soma de a[0..i-1][0..j-1]
vector<vector<ll>> prefixos2d(const vector<vector<int>> &a) {
    int n = a.size(), m = a[0].size();
    vector<vector<ll>> P(n + 1, vector<ll>(m + 1, 0));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            // inclusão-exclusão
            P[i + 1][j + 1] = a[i][j] + P[i][j + 1] + P[i + 1][j] - P[i][j];
    return P;  // soma(r1..r2, c1..c2) = P[r2+1][c2+1] - P[r1][c2+1] - P[r2+1][c1] + P[r1][c1]
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    vector<vector<int>> a(8, vector<int>(9));
    for (auto& l : a)
        for (int& x : l)
            x = (int)sorteia(-9, 9);
    auto P = prefixos2d(a);
    for (int r1 = 0; r1 < 8; r1++)
        for (int r2 = r1; r2 < 8; r2++)
            for (int c1 = 0; c1 < 9; c1++)
                for (int c2 = c1; c2 < 9; c2++) {
                    ll s = 0;
                    for (int i = r1; i <= r2; i++)
                        for (int j = c1; j <= c2; j++)
                            s += a[i][j];
                    CHECA(P[r2 + 1][c2 + 1] - P[r1][c2 + 1] - P[r2 + 1][c1] + P[r1][c1] ==
                          s);
                }
}
#endif
