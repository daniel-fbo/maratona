// Componentes fortemente conexas (Kosaraju)
// custo: O(n + m)
// uso: Quem alcança quem nos dois sentidos; condensar em DAG.
#include "../base.h"

// >>>
struct Kosaraju {
    int n, ncomp = 0;
    vector<vector<int>> g, gt;  // grafo e transposto
    vector<int> ordem, comp;
    vector<bool> vis;
    Kosaraju(int n) : n(n), g(n), gt(n) {}
    void add(int u, int v) { g[u].push_back(v); gt[v].push_back(u); }
    void dfs1(int u) {
        vis[u] = true;
        for (int v : g[u]) if (!vis[v]) dfs1(v);
        ordem.push_back(u);  // ordem de término
    }
    void dfs2(int u, int c) {
        comp[u] = c;
        for (int v : gt[u]) if (comp[v] == -1) dfs2(v, c);
    }
    int resolve() {
        vis.assign(n, false);
        for (int u = 0; u < n; u++) if (!vis[u]) dfs1(u);
        comp.assign(n, -1);
        for (int i = n - 1; i >= 0; i--) {  // do último a terminar para o primeiro
            int u = ordem[i];
            if (comp[u] == -1) dfs2(u, ncomp++);
        }
        return ncomp;  // comps saem em ordem topológica do condensado
    }
    vector<vector<int>> condensa() {  // aresta entre componentes diferentes
        vector<vector<int>> dag(ncomp);
        for (int u = 0; u < n; u++)
            for (int v : g[u]) if (comp[u] != comp[v]) dag[comp[u]].push_back(comp[v]);
        return dag;  // (pode ter arestas repetidas; sort+unique se precisar)
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    auto sorteado = [](int n, int m, bool dirigido) {
        vector<vector<int>> g(n);
        while (m--) {
            int a = (int)sorteia(0, n - 1), b = (int)sorteia(0, n - 1);
            if (a == b)
                continue;
            g[a].push_back(b);
            if (!dirigido)
                g[b].push_back(a);
        }
        return g;
    };
    auto alcanca = [](const vector<vector<int>>& g) {
        int n = g.size();
        vector<vector<bool>> r(n, vector<bool>(n, false));
        for (int i = 0; i < n; i++) {
            r[i][i] = true;
            for (int v : g[i])
                r[i][v] = true;
        }
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    if (r[i][k] && r[k][j])
                        r[i][j] = true;
        return r;
    };

    for (int t = 0; t < 200; t++) {
        auto g = sorteado(8, 12, true);
        auto r = alcanca(g);
        Kosaraju k(8);
        for (int u = 0; u < 8; u++)
            for (int v : g[u])
                k.add(u, v);
        CHECA(k.resolve() == *max_element(k.comp.begin(), k.comp.end()) + 1);
        CHECA((int)k.condensa().size() == k.ncomp);
        for (int u = 0; u < 8; u++)
            for (int v = 0; v < 8; v++)
                CHECA((k.comp[u] == k.comp[v]) == (r[u][v] && r[v][u]));
        for (int u = 0; u < 8; u++)
            for (int v : g[u])
                CHECA(k.comp[u] <= k.comp[v]);
    }
}
#endif
