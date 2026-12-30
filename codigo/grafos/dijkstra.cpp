// Dijkstra
// custo: O((n + m) log n)
// uso: Menor caminho de uma origem com pesos maiores ou iguais a zero.
// cuidado: Com peso negativo dá resposta errada: use Bellman-Ford.
#include "../base.h"

// >>>
const ll INF = LLONG_MAX / 4;
vector<ll> dijkstra(const vector<vector<pair<int, ll>>> &g, int s, vector<int> &pai) {
    int n = g.size();
    vector<ll> dist(n, INF);
    pai.assign(n, -1);
    // (dist, vértice), menor 1º
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
    dist[s] = 0; pq.push({0, s});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;        // entrada velha (já achamos melhor): ignora
        for (auto [v, w] : g[u])
            if (dist[u] + w < dist[v]) {  // relaxa: passar por u é melhor
                dist[v] = dist[u] + w;
                pai[v] = u;
                pq.push({dist[v], v});    // sem decrease-key: empilha de novo
            }
    }
    return dist;  // INF = inalcançável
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
            ll w = sorteia(0, 9);
            g[a].push_back({b, w});
            d[a][b] = min(d[a][b], w);
        }
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        vector<int> pai;
        auto r = dijkstra(g, 0, pai);
        for (int i = 0; i < n; i++)
            CHECA(d[0][i] == oo ? r[i] == INF : r[i] == d[0][i]);
    }
}
#endif
