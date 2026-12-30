// Emparelhamento bipartido (Kuhn)
// custo: O(n * m)
// uso: Tarefa para pessoa, uma cada; até uns 5000 vértices.
#include "../base.h"

// >>>
struct Kuhn {
    const vector<vector<int>> &g;  // g[u] = vizinhos do lado direito
    vector<int> par;               // par[v] = quem ficou com v, ou -1
    vector<int> vis;
    int volta = 0;
    Kuhn(const vector<vector<int>> &g, int m) : g(g), par(m, -1), vis(m, 0) {}
    bool tenta(int u) {
        for (int v : g[u]) {
            if (vis[v] == volta) continue;
            vis[v] = volta;
            if (par[v] == -1 || tenta(par[v])) { par[v] = u; return true; }  // desloca o dono
        }
        return false;
    }
    int resolve() {
        int r = 0;
        for (int u = 0; u < (int)g.size(); u++) { volta++; r += tenta(u); }
        return r;
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 300; t++) {
        int n = (int)sorteia(1, 6), m = (int)sorteia(1, 6);
        vector<vector<int>> g(n);
        for (int u = 0; u < n; u++)
            for (int v = 0; v < m; v++)
                if (!sorteia(0, 2))
                    g[u].push_back(v);
        function<int(int, int)> f = [&](int u, int us) {
            if (u == n)
                return 0;
            int b = f(u + 1, us);
            for (int v : g[u])
                if (!(us >> v & 1))
                    b = max(b, 1 + f(u + 1, us | 1 << v));
            return b;
        };
        Kuhn k(g, m);
        CHECA(k.resolve() == f(0, 0));
    }
}
#endif
