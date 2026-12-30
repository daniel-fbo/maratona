// Componentes fortemente conexas (Tarjan)
// custo: O(n + m)
// uso: O mesmo, em uma DFS só.
#include "../base.h"

// >>>
struct Tarjan {
    vector<vector<int>> g;
    vector<int> tin, low, comp, pilha;
    vector<bool> naPilha;
    int t = 0, nc = 0;
    Tarjan(const vector<vector<int>> &g) : g(g) {}
    void dfs(int u) {
        tin[u] = low[u] = t++;
        pilha.push_back(u); naPilha[u] = true;
        for (int v : g[u]) {
            if (tin[v] == -1) { dfs(v); low[u] = min(low[u], low[v]); }  // filho na árvore
            else if (naPilha[v]) low[u] = min(low[u], tin[v]);  // aresta de volta
        }
        if (low[u] == tin[u]) {  // u é raiz de uma CFC
            while (true) {
                int v = pilha.back(); pilha.pop_back(); naPilha[v] = false;
                comp[v] = nc;
                if (v == u) break;
            }
            nc++;
        }
    }
    int resolve() {
        int n = g.size();
        tin.assign(n, -1); low.assign(n, 0); comp.assign(n, -1); naPilha.assign(n, false);
        for (int u = 0; u < n; u++) if (tin[u] == -1) dfs(u);
        return nc;  // aqui as CFCs saem em ordem topológica INVERSA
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
        Tarjan k(g);
        k.resolve();
        for (int u = 0; u < 8; u++)
            for (int v = 0; v < 8; v++)
                CHECA((k.comp[u] == k.comp[v]) == (r[u][v] && r[v][u]));
        for (int u = 0; u < 8; u++)
            for (int v : g[u])
                CHECA(k.comp[u] >= k.comp[v]);
    }
}
#endif
