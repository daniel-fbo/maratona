// PD em intervalos: cadeia de matrizes
// custo: O(n³)
// uso: Juntar vizinhos, cortar vara, estourar balões.
#include "../base.h"

// >>>
ll cadeia_matrizes(const vector<ll> &d) {  // matriz i tem tamanho d[i] x d[i+1]
    int n = (int)d.size() - 1;
    vector<vector<ll>> dp(n, vector<ll>(n, 0));
    for (int tam = 2; tam <= n; tam++)     // por tamanho: os menores já estão prontos
        for (int l = 0; l + tam <= n; l++) {
            int r = l + tam - 1;
            dp[l][r] = LLONG_MAX;
            for (int k = l; k < r; k++)  // última junção: [l..k] com [k+1..r]
                dp[l][r] = min(dp[l][r], dp[l][k] + dp[k + 1][r] + d[l] * d[k + 1] * d[r + 1]);
        }
    return dp[0][n - 1];
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    CHECA(cadeia_matrizes({30, 35, 15, 5, 10, 20, 25}) == 15125 &&
          cadeia_matrizes({3, 4}) == 0);
    for (int t = 0; t < 100; t++) {
        vector<ll> d((int)sorteia(2, 7));
        for (ll& x : d)
            x = sorteia(1, 9);
        function<ll(vector<ll>)> f = [&](vector<ll> v) {
            if (v.size() == 2)
                return 0LL;
            ll b = LLONG_MAX;
            for (size_t i = 1; i + 1 < v.size(); i++) {
                auto w = v;
                w.erase(w.begin() + i);
                b = min(b, v[i - 1] * v[i] * v[i + 1] + f(w));
            }
            return b;
        };
        CHECA(cadeia_matrizes(d) == f(d));
    }
}
#endif
