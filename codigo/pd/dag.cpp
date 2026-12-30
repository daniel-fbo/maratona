// PD em DAG: maior caminho e contagem
// custo: O(n + m)
// uso: Dependências com duração; quantos caminhos existem.
#include "../base.h"
#include "../grafos/topologica-kahn.cpp"

// >>>
pair<vector<ll>, vector<ll>> dag(const vector<vector<pair<int, ll>>> &g, int s,
                                 ll MOD = 1e9 + 7) {
    int n = g.size();
    vector<vector<int>> h(n);
    for (int u = 0; u < n; u++) for (auto [v, w] : g[u]) h[u].push_back(v);
    vector<ll> maior(n, LLONG_MIN), formas(n, 0);  // LLONG_MIN = não chega
    maior[s] = 0; formas[s] = 1;
    for (int u : topo_kahn(h)) {
        if (maior[u] == LLONG_MIN) continue;
        for (auto [v, w] : g[u]) {
            maior[v] = max(maior[v], maior[u] + w);
            formas[v] = (formas[v] + formas[u]) % MOD;
        }
    }
    return {maior, formas};
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 200; t++) {
        int n = 7;
        vector<vector<pair<int, ll>>> g(n);
        for (int m = 0; m < 10; m++) {
            int a = (int)sorteia(0, n - 2), b = (int)sorteia(a + 1, n - 1);
            g[a].push_back({b, sorteia(-5, 9)});
        }
        vector<ll> mx(n, LLONG_MIN), c(n, 0);
        function<void(int, ll)> f = [&](int u, ll d) {
            mx[u] = max(mx[u], d);
            c[u]++;
            for (auto [v, w] : g[u])
                f(v, d + w);
        };
        f(0, 0);
        auto [a, b] = dag(g, 0);
        CHECA(a == mx && b == c);
    }
}
#endif
