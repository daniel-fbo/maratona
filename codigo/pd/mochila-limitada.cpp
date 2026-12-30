// Mochila com quantidades
// custo: O(W * soma de log q)
// uso: Cada item tem q cópias.
#include "../base.h"

// >>>
// parte q cópias em pacotes de 1, 2, 4, ...: qualquer quantidade até q é soma de pacotes
ll mochila_limitada(const vector<array<ll, 3>> &itens, int W) {  // {peso, valor, q}
    vector<ll> dp(W + 1, 0);
    for (auto [p, v, q] : itens)
        for (ll k = 1; q > 0; k *= 2) {
            ll c = min(k, q);
            q -= c;
            for (ll w = W; w >= c * p; w--) dp[w] = max(dp[w], dp[w - c * p] + c * v);
        }
    return dp[W];
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 200; t++) {
        int n = (int)sorteia(1, 4), W = (int)sorteia(0, 25);
        vector<array<ll, 3>> a(n);
        for (auto& [p, v, q] : a)
            p = sorteia(1, 8), v = sorteia(1, 9), q = sorteia(0, 6);
        function<ll(int, ll)> f = [&](int i, ll w) {
            if (i == n)
                return 0LL;
            ll b = 0;
            for (ll k = 0; k <= a[i][2] && k * a[i][0] <= w; k++)
                b = max(b, k * a[i][1] + f(i + 1, w - k * a[i][0]));
            return b;
        };
        CHECA(mochila_limitada(a, W) == f(0, W));
    }
}
#endif
