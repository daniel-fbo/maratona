// Heavy-light decomposition
// custo: O(log² n) por consulta
// uso: Soma ou máximo no caminho entre dois vértices, com updates.
#include "../base.h"
#include "arvore-basica.cpp"
#include "../estruturas/segment-tree.cpp"

// >>>
struct HLD {
    Arvore a;
    vector<int> topo, pos;  // topo da cadeia; posição no vetor
    SegIter seg;
    HLD(const vector<vector<int>> &g, const vector<ll> &val)
        : a(g), topo(g.size()), pos(g.size()), seg(vector<ll>(g.size(), 0)) {
        vector<int> pesado(g.size(), -1);
        for (int v : a.ordem)
            if (int p = a.pai[v]; p != -1 && (pesado[p] == -1 || a.tam[v] > a.tam[pesado[p]]))
                pesado[p] = v;
        int t = 0;
        for (int v : a.ordem)  // cada vértice leve (ou raiz) abre uma cadeia
            if (a.pai[v] == -1 || pesado[a.pai[v]] != v)
                for (int u = v; u != -1; u = pesado[u]) { topo[u] = v; pos[u] = t++; }
        for (size_t v = 0; v < g.size(); v++) seg.update(pos[v], val[v]);
    }
    void update(int v, ll x) { seg.update(pos[v], x); }
    ll caminho(int u, int v) {        // soma dos vértices entre u e v
        ll s = 0;
        while (topo[u] != topo[v]) {  // sobe a cadeia de topo mais fundo
            if (a.prof[topo[u]] < a.prof[topo[v]]) swap(u, v);
            s += seg.query(pos[topo[u]], pos[u] + 1);
            u = a.pai[topo[u]];
        }
        if (pos[u] > pos[v]) swap(u, v);
        return s + seg.query(pos[u], pos[v] + 1);
    }
};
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
        vector<ll> w(n);
        for (ll& x : w)
            x = sorteia(-9, 9);
        HLD h(g, w);
        for (int q = 0; q < 30; q++) {
            int u = (int)sorteia(0, n - 1), v = (int)sorteia(0, n - 1);
            w[u] = sorteia(-9, 9);
            h.update(u, w[u]);
            u = (int)sorteia(0, n - 1);
            ll s = 0;
            for (int x = 0; x < n; x++)
                if (d[u][x] + d[x][v] == d[u][v])
                    s += w[x];
            CHECA(h.caminho(u, v) == s);
        }
    }
}
#endif
