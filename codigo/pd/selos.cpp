// Selos e troco
// custo: O(n * V)
// uso: Mínimo de moedas, ou número de formas, com repetição.
// cuidado: Moeda no laço de fora conta combinações; valor no de fora conta ordens.
#include "../base.h"

// >>>
int min_selos(const vector<int> &val, int V, vector<int> &usados) {  // -1 se impossível
    const int INF = INT_MAX / 2;
    vector<int> dp(V + 1, INF), ult(V + 1, -1);  // ult[v] = último selo usado para chegar em v
    dp[0] = 0;
    for (int v = 1; v <= V; v++)
        for (int s : val)
            if (s <= v && dp[v - s] + 1 < dp[v]) { dp[v] = dp[v - s] + 1; ult[v] = s; }
    usados.clear();
    if (dp[V] >= INF) return -1;
    for (int v = V; v > 0; v -= ult[v]) usados.push_back(ult[v]);  // reconstrução
    return dp[V];
}

ll formas(const vector<int> &val, int V, ll MOD = 1e9 + 7) {
    vector<ll> dp(V + 1, 0);
    dp[0] = 1;                        // pagar 0: uma forma (nenhum selo)
    for (int s : val)                 // selo NO LAÇO DE FORA: conta combinações
        for (int v = s; v <= V; v++)  // (laços trocados contariam ordens diferentes)
            dp[v] = (dp[v] + dp[v - s]) % MOD;
    return dp[V];
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 200; t++) {
        set<int> s;
        int n = (int)sorteia(1, 3);
        while ((int)s.size() < n)
            s.insert((int)sorteia(1, 7));
        vector<int> v(s.begin(), s.end()), u;
        int V = (int)sorteia(0, 18);
        function<pair<int, ll>(size_t, int)> f = [&](size_t i, int r) -> pair<int, ll> {
            if (i == v.size())
                return {r ? 999 : 0, r == 0};
            int b = 999;
            ll c = 0;
            for (int k = 0; k * v[i] <= r; k++) {
                auto [x, y] = f(i + 1, r - k * v[i]);
                b = min(b, x + k);
                c += y;
            }
            return {b, c};
        };
        auto [b, c] = f(0, V);
        int r = min_selos(v, V, u);
        CHECA(r == (b >= 999 ? -1 : b) && formas(v, V) == c);
        if (r >= 0)
            CHECA(accumulate(u.begin(), u.end(), 0) == V && (int)u.size() == r);
    }
}
#endif
