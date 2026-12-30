// Mochila 0/1 e ilimitada
// custo: O(n * W)
// uso: Escolher itens com capacidade limitada.
// cuidado: Em 1D, w de trás para frente é 0/1; de frente é ilimitada.
#include "../base.h"

// >>>
ll mochila01(const vector<int> &p, const vector<ll> &v, int W, vector<int> &escolhidos) {
    int n = p.size();
    vector<vector<ll>> dp(n + 1, vector<ll>(W + 1, 0));  // base: dp[0][*] = 0
    for (int i = 1; i <= n; i++)
        for (int w = 0; w <= W; w++) {
            dp[i][w] = dp[i - 1][w];                     // não pega o item i-1
            if (p[i - 1] <= w)
                dp[i][w] = max(dp[i][w], dp[i - 1][w - p[i - 1]] + v[i - 1]);  // pega
        }
    escolhidos.clear();
    for (int i = n, w = W; i > 0; i--)  // reconstrução: de trás para frente
        // mudou = pegou
        if (dp[i][w] != dp[i - 1][w]) { escolhidos.push_back(i - 1); w -= p[i - 1]; }
    return dp[n][W];
}

ll mochila01_1d(const vector<int> &p, const vector<ll> &v, int W) {
    vector<ll> dp(W + 1, 0);
    for (size_t i = 0; i < p.size(); i++)
        for (int w = W; w >= p[i]; w--)  // DE TRÁS PARA FRENTE: 0/1
            dp[w] = max(dp[w], dp[w - p[i]] + v[i]);
    return dp[W];
}

ll mochila_ilimitada(const vector<int> &p, const vector<ll> &v, int W) {
    vector<ll> dp(W + 1, 0);
    for (size_t i = 0; i < p.size(); i++)
        for (int w = p[i]; w <= W; w++)  // de frente: pode repetir o item
            dp[w] = max(dp[w], dp[w - p[i]] + v[i]);
    return dp[W];
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 200; t++) {
        int n = (int)sorteia(1, 8), W = (int)sorteia(0, 20);
        auto p = teste::vetor(n, 1, 9);
        vector<ll> v(n);
        for (ll& x : v)
            x = sorteia(1, 20);
        ll b = 0;
        for (int m = 0; m < (1 << n); m++) {
            ll s = 0, w = 0;
            for (int i = 0; i < n; i++)
                if (m >> i & 1)
                    s += v[i], w += p[i];
            if (w <= W)
                b = max(b, s);
        }
        vector<int> e;
        CHECA(mochila01(p, v, W, e) == b && mochila01_1d(p, v, W) == b);
        ll s = 0, w = 0;
        for (int i : e)
            s += v[i], w += p[i];
        CHECA(s == b && w <= W);
        function<ll(int)> f = [&](int c) {
            ll r = 0;
            for (int i = 0; i < n; i++)
                if (p[i] <= c)
                    r = max(r, v[i] + f(c - p[i]));
            return r;
        };
        if (W <= 9)
            CHECA(mochila_ilimitada(p, v, W) == f(W));
    }
}
#endif
