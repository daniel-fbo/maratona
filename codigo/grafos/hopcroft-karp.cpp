// Emparelhamento bipartido (Hopcroft-Karp)
// custo: O(m * √n)
// uso: O mesmo, com 10⁵ vértices.
#include "../base.h"

// >>>
struct HopcroftKarp {
    const vector<vector<int>> &g;
    vector<int> pe, pd, niv, it;  // par da esquerda, par da direita
    HopcroftKarp(const vector<vector<int>> &g, int m)
            : g(g), pe(g.size(), -1), pd(m, -1), niv(g.size()), it(g.size()) {}
    bool bfs() {                  // camadas a partir dos livres
        queue<int> q;
        bool achou = false;
        for (size_t u = 0; u < g.size(); u++) {
            niv[u] = pe[u] == -1 ? 0 : -1;
            if (pe[u] == -1) q.push(u);
        }
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : g[u]) {
                int w = pd[v];
                if (w == -1) achou = true;
                else if (niv[w] == -1) { niv[w] = niv[u] + 1; q.push(w); }
            }
        }
        return achou;
    }
    bool dfs(int u) {
        for (int &i = it[u]; i < (int)g[u].size(); i++) {
            int v = g[u][i], w = pd[v];
            if (w == -1 || (niv[w] == niv[u] + 1 && dfs(w))) {
                pe[u] = v;
                pd[v] = u;
                return true;
            }
        }
        return false;
    }
    int resolve() {
        int r = 0;
        while (bfs()) {
            fill(it.begin(), it.end(), 0);
            for (size_t u = 0; u < g.size(); u++) if (pe[u] == -1) r += dfs(u);
        }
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
        HopcroftKarp k(g, m);
        CHECA(k.resolve() == f(0, 0));
    }
}
#endif
