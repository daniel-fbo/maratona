// Bellman-Ford
// custo: O(n * m)
// uso: Pesos negativos, ciclo negativo, restrições de diferença.
#include "../base.h"

// >>>
const ll INF = LLONG_MAX / 4;
struct ArestaW { int u, v; ll w; };
// devolve false se há ciclo negativo alcançável de s; 'ruim[v]' = distância -infinito
bool bellman_ford(int n, const vector<ArestaW> &E, int s, vector<ll> &dist,
                  vector<bool> &ruim) {
    dist.assign(n, INF);
    ruim.assign(n, false);
    dist[s] = 0;
    for (int it = 0; it < n - 1; it++) {
        bool mudou = false;
        for (auto &e : E)
            // nunca relaxe a partir de INF
            if (dist[e.u] != INF && dist[e.u] + e.w < dist[e.v]) {
                dist[e.v] = dist[e.u] + e.w;
                mudou = true;
            }
        if (!mudou) break;  // estabilizou cedo
    }
    bool neg = false;
    for (int it = 0; it < n; it++)  // propaga o "-infinito" por n rodadas
        for (auto &e : E)
            if (dist[e.u] != INF && (ruim[e.u] || dist[e.u] + e.w < dist[e.v])) {
                ruim[e.v] = true;   // ainda melhora: afetado por ciclo negativo
                neg = true;
            }
    return !neg;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    int neg = 0;
    for (int t = 0; t < 400; t++) {
        int n = 6;
        vector<ArestaW> E;
        vector<vector<ll>> d(n, vector<ll>(n, INF));
        for (int i = 0; i < n; i++)
            d[i][i] = 0;
        for (int m = 0; m < 9; m++) {
            int a = (int)sorteia(0, n - 1), b = (int)sorteia(0, n - 1);
            ll w = sorteia(-3, 9);
            E.push_back({a, b, w});
            d[a][b] = min(d[a][b], w);
        }
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    if (d[i][k] < INF && d[k][j] < INF)
                        d[i][j] = max(-INF / 8, min(d[i][j], d[i][k] + d[k][j]));
        vector<ll> r;
        vector<bool> ruim;
        bool ok = bellman_ford(n, E, 0, r, ruim), b = true;
        for (int v = 0; v < n; v++) {
            bool x = false;
            for (int c = 0; c < n; c++)
                x |= d[c][c] < 0 && d[0][c] < INF && d[c][v] < INF;
            CHECA(x == ruim[v]);
            b &= !x;
            if (!x)
                CHECA(r[v] == d[0][v]);
        }
        CHECA(ok == b);
        neg += !ok;
    }
    CHECA(neg > 20);
}
#endif
