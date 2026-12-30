// Fluxo de custo mínimo
// custo: O(fluxo * n * m) no pior caso
// uso: Fluxo máximo gastando o mínimo; atribuição com custo.
// cuidado: Ciclo de custo negativo na entrada trava o algoritmo.
#include "../base.h"

// >>>
struct CustoMinimo {
    struct Ar { int v; ll cap, custo; };
    vector<Ar> e;
    vector<vector<int>> g;
    CustoMinimo(int n) : g(n) {}
    void add(int u, int v, ll cap, ll custo) {
        g[u].push_back(e.size()); e.push_back({v, cap, custo});
        g[v].push_back(e.size()); e.push_back({u, 0, -custo});
    }
    pair<ll, ll> resolve(int s, int t, ll quer = LLONG_MAX) {  // (fluxo, custo)
        ll fluxo = 0, custo = 0;
        while (fluxo < quer) {
            vector<ll> d(g.size(), LLONG_MAX);
            vector<int> vem(g.size(), -1);
            vector<bool> na(g.size(), false);
            queue<int> q; q.push(s); d[s] = 0;
            while (!q.empty()) {  // SPFA: aceita custo negativo
                int u = q.front(); q.pop(); na[u] = false;
                for (int i : g[u]) if (e[i].cap > 0 && d[u] + e[i].custo < d[e[i].v]) {
                    d[e[i].v] = d[u] + e[i].custo; vem[e[i].v] = i;
                    if (!na[e[i].v]) { na[e[i].v] = true; q.push(e[i].v); }
                }
            }
            if (d[t] == LLONG_MAX) break;
            ll f = quer - fluxo;
            for (int v = t; v != s; v = e[vem[v] ^ 1].v) f = min(f, e[vem[v]].cap);
            for (int v = t; v != s; v = e[vem[v] ^ 1].v) {
                e[vem[v]].cap -= f;
                e[vem[v] ^ 1].cap += f;
            }
            fluxo += f; custo += f * d[t];
        }
        return {fluxo, custo};
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 200; t++) {
        int n = (int)sorteia(1, 5);
        vector<vector<ll>> c(n, vector<ll>(n));
        CustoMinimo m(2 * n + 2);
        int s = 2 * n, f = s + 1;
        for (int i = 0; i < n; i++) {
            m.add(s, i, 1, 0);
            m.add(n + i, f, 1, 0);
            for (int j = 0; j < n; j++)
                c[i][j] = sorteia(-9, 9), m.add(i, n + j, 1, c[i][j]);
        }
        vector<int> p(n);
        iota(p.begin(), p.end(), 0);
        ll b = LLONG_MAX;
        do {
            ll x = 0;
            for (int i = 0; i < n; i++)
                x += c[i][p[i]];
            b = min(b, x);
        } while (next_permutation(p.begin(), p.end()));
        CHECA(m.resolve(s, f) == make_pair((ll)n, b));
    }
}
#endif
