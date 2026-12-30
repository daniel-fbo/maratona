// Kruskal
// custo: O(m log m)
// uso: Ligar tudo com custo mínimo, arestas em lista.
#include "../base.h"
#include "../estruturas/dsu.cpp"

// >>>
struct E3 { int u, v; ll w; };
ll kruskal(int n, vector<E3> es, vector<E3> &escolhidas) {
    sort(es.begin(), es.end(), [](const E3 &a, const E3 &b) { return a.w < b.w; });
    DSU d(n);
    ll total = 0;
    escolhidas.clear();
    for (auto &e : es)
        if (d.unite(e.u, e.v)) {  // une componentes diferentes
            total += e.w;
            escolhidas.push_back(e);
        }
    return (int)escolhidas.size() == n - 1 ? total : -1;  // -1: grafo desconexo (floresta)
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 200; t++) {
        int n = 6;
        vector<tuple<ll, int, int>> e;
        int m = (int)sorteia(3, 9);
        while (m--) {
            int a = (int)sorteia(0, n - 1), b = (int)sorteia(0, n - 1);
            if (a != b)
                e.push_back({sorteia(1, 20), a, b});
        }
        ll b = -1;
        for (int k = 0; k < (1 << e.size()); k++)
            if (__builtin_popcount(k) == n - 1) {
                vector<int> c(n);
                iota(c.begin(), c.end(), 0);
                ll s = 0;
                int j = 0;
                for (size_t i = 0; i < e.size(); i++)
                    if (k >> i & 1) {
                        auto [w, u, v] = e[i];
                        int x = c[u], y = c[v];
                        j += x != y;
                        s += w;
                        for (int& z : c)
                            if (z == x)
                                z = y;
                    }
                if (j == n - 1 && (b < 0 || s < b))
                    b = s;
            }
        vector<E3> x, y;
        for (auto [w, u, v] : e)
            x.push_back({u, v, w});
        CHECA(kruskal(n, x, y) == b);
    }
}
#endif
