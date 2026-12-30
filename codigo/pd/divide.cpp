// Otimização por divisão e conquista
// custo: O(k * n log n)
// uso: Partir em k grupos, custo com ponto ótimo monótono.
// cuidado: Antes de usar, confira numa força bruta que o ótimo é monótono.
#include "../base.h"

// >>>
// dp[k][i] = min em j < i de dp[k-1][j] + custo(j, i), com opt(i) <= opt(i + 1)
template <class C> ll particiona(int n, int k, C custo) {
    const ll INF = 4e18;
    vector<ll> ant(n + 1, INF), cur(n + 1);
    ant[0] = 0;
    function<void(int, int, int, int)> f = [&](int l, int r, int ol, int orr) {
        if (l > r) return;
        int m = (l + r) / 2, opt = ol;
        cur[m] = INF;
        for (int j = ol; j <= min(m - 1, orr); j++)
            if (ant[j] < INF && ant[j] + custo(j, m) < cur[m]) {
                cur[m] = ant[j] + custo(j, m);
                opt = j;
            }
        f(l, m - 1, ol, opt);   // o ótimo da esquerda não passa de opt
        f(m + 1, r, opt, orr);  // o da direita não vem antes
    };
    for (int g = 0; g < k; g++) { f(0, n, 0, n); swap(ant, cur); }
    return ant[n];
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 100; t++) {
        int n = (int)sorteia(1, 14), k = (int)sorteia(1, n);
        vector<ll> s(n + 1, 0);
        for (int i = 0; i < n; i++)
            s[i + 1] = s[i] + sorteia(1, 9);
        auto c = [&](int j, int i) { return (s[i] - s[j]) * (s[i] - s[j]); };
        vector<vector<ll>> d(k + 1, vector<ll>(n + 1, 4e18));
        d[0][0] = 0;
        for (int g = 1; g <= k; g++)
            for (int i = 1; i <= n; i++)
                for (int j = 0; j < i; j++)
                    if (d[g - 1][j] < 4e18)
                        d[g][i] = min(d[g][i], d[g - 1][j] + c(j, i));
        CHECA(particiona(n, k, c) == d[k][n]);
    }
}
#endif
