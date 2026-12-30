// BFS 0-1
// custo: O(n + m)
// uso: Pesos só 0 ou 1: quebrar parede custa 1, andar custa 0.
#include "../base.h"

// >>>
const ll INF = LLONG_MAX / 4;
vector<ll> bfs01(const vector<vector<pair<int, int>>> &g, int s) {  // pesos só 0 ou 1
    vector<ll> d(g.size(), INF);
    deque<int> dq;
    d[s] = 0; dq.push_back(s);
    while (!dq.empty()) {
        int u = dq.front(); dq.pop_front();
        for (auto [v, w] : g[u])
            if (d[u] + w < d[v]) {
                d[v] = d[u] + w;
                if (w == 0) dq.push_front(v); else dq.push_back(v);  // 0 na frente, 1 atrás
            }
    }
    return d;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    const ll oo = 1e15;
    for (int t = 0; t < 200; t++) {
        int n = 7;
        vector<vector<pair<int, ll>>> g(n);
        vector<vector<ll>> d(n, vector<ll>(n, oo));
        for (int i = 0; i < n; i++)
            d[i][i] = 0;
        for (int m = 0; m < 14; m++) {
            int a = (int)sorteia(0, n - 1), b = (int)sorteia(0, n - 1);
            ll w = sorteia(0, 1);
            g[a].push_back({b, w});
            d[a][b] = min(d[a][b], w);
        }
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        vector<vector<pair<int, int>>> h(n);
        for (int u = 0; u < n; u++)
            for (auto [v, w] : g[u])
                h[u].push_back({v, (int)w});
        auto r = bfs01(h, 0);
        for (int i = 0; i < n; i++)
            CHECA(d[0][i] == oo ? r[i] == INF : r[i] == d[0][i]);
    }
}
#endif
