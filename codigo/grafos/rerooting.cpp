// Rerooting: soma das distâncias
// custo: O(n)
// uso: A resposta de cada vértice como se ele fosse a raiz.
#include "../base.h"
#include "arvore-basica.cpp"

// >>>
vector<ll> soma_distancias(const vector<vector<int>> &g) {  // r[v] = soma de dist(v, u)
    Arvore a(g);
    ll n = g.size();
    vector<ll> r(n, 0);
    for (int v : a.ordem) r[0] += a.prof[v];                // resposta da raiz, direto
    for (int v : a.ordem)
        if (v != 0) r[v] = r[a.pai[v]] + n - 2 * a.tam[v];  // tam[v] ficam 1 mais perto,
    return r;                                               // n - tam[v] ficam 1 mais longe
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 150; t++) {
        int n = (int)sorteia(1, 14);
        vector<vector<int>> g(n);
        vector<vector<int>> d(n, vector<int>(n, 99));
        for (int i = 0; i < n; i++)
            d[i][i] = 0;
        for (int i = 1; i < n; i++) {
            int p = (int)sorteia(0, i - 1);
            g[i].push_back(p);
            g[p].push_back(i);
            d[i][p] = d[p][i] = 1;
        }
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        auto r = soma_distancias(g);
        for (int v = 0; v < n; v++)
            CHECA(r[v] == accumulate(d[v].begin(), d[v].end(), 0LL));
    }
}
#endif
