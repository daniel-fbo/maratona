// Ordenação topológica por DFS
// custo: O(n + m)
// uso: Quando você já sabe que é um DAG.
// cuidado: Não detecta ciclo.
#include "../base.h"

// >>>
void topo_dfs(const vector<vector<int>> &g, int u, vector<bool> &vis, vector<int> &out) {
    vis[u] = true;
    for (int v : g[u]) if (!vis[v]) topo_dfs(g, v, vis, out);
    out.push_back(u);  // terminou: entra na pós-ordem
}

vector<int> topo(const vector<vector<int>> &g) {  // pressupõe DAG (use cores para checar)
    int n = g.size();
    vector<bool> vis(n, false);
    vector<int> out;
    for (int u = 0; u < n; u++) if (!vis[u]) topo_dfs(g, u, vis, out);
    reverse(out.begin(), out.end());  // inverte: fontes primeiro
    return out;
}

// DP em DAG (ex.: maior caminho): percorra 'topo' e relaxe dp[v] = max(dp[v], dp[u] + w)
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
        auto g = sorteado(7, 7, true);
        auto r = alcanca(g);
        bool c = false;
        for (int u = 0; u < 7; u++)
            for (int v : g[u])
                c |= r[v][u];
        if (c)
            continue;
        auto o = topo(g);
        vector<int> pos(7);
        for (int i = 0; i < 7; i++)
            pos[o[i]] = i;
        for (int u = 0; u < 7; u++)
            for (int v : g[u])
                CHECA(pos[u] < pos[v]);
    }
}
#endif
