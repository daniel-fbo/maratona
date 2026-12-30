// PD com máscara: caixeiro viajante
// custo: O(2^n * n²)
// uso: Visitar ou atribuir tudo com n até uns 20.
#include "../base.h"

// >>>
// sai de 0, passa por todos e volta a 0
ll caixeiro(const vector<vector<ll>> &d) {
    int n = d.size();
    const ll INF = 4e18;
    vector<vector<ll>> dp(1 << n, vector<ll>(n, INF));  // dp[visitados][último]
    dp[1][0] = 0;
    for (int m = 1; m < (1 << n); m += 2)               // m sempre contém o vértice 0
        for (int u = 0; u < n; u++) {
            if (dp[m][u] == INF) continue;
            for (int v = 0; v < n; v++)
                if (!(m >> v & 1))
                    dp[m | 1 << v][v] = min(dp[m | 1 << v][v], dp[m][u] + d[u][v]);
        }
    ll best = INF;
    for (int u = 0; u < n; u++)
        if (dp[(1 << n) - 1][u] != INF) best = min(best, dp[(1 << n) - 1][u] + d[u][0]);
    return best;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 60; t++) {
        int n = (int)sorteia(2, 7);
        vector<vector<ll>> d(n, vector<ll>(n));
        for (auto& l : d)
            for (ll& x : l)
                x = sorteia(1, 30);
        vector<int> o(n);
        iota(o.begin(), o.end(), 0);
        ll b = LLONG_MAX;
        do {
            ll s = 0;
            for (int i = 0; i < n; i++)
                s += d[o[i]][o[(i + 1) % n]];
            b = min(b, s);
        } while (next_permutation(o.begin() + 1, o.end()));
        CHECA(caixeiro(d) == b);
    }
}
#endif
