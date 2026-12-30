// Ordenação topológica (Kahn)
// custo: O(n + m)
// uso: Pré-requisitos, com detecção de ciclo e menor ordem lexicográfica.
#include "../base.h"

// >>>
vector<int> topo_kahn(const vector<vector<int>> &g) {  // vazio se tiver ciclo
    int n = g.size();
    vector<int> indeg(n, 0), ordem;
    for (int u = 0; u < n; u++) for (int v : g[u]) indeg[v]++;
    queue<int> q;  // trocar por priority_queue<int, vector<int>, greater<int>>
    for (int u = 0; u < n; u++) if (indeg[u] == 0) q.push(u);  // dá a menor ordem lexicográfica
    while (!q.empty()) {
        int u = q.front(); q.pop();
        ordem.push_back(u);
        for (int v : g[u])
            if (--indeg[v] == 0) q.push(v);  // última dependência de v resolvida
    }
    if ((int)ordem.size() < n) return {};  // alguém nunca chegou a 0: ciclo
    return ordem;
}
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
        auto o = topo_kahn(g);
        CHECA(o.empty() == c);
        if (c)
            continue;
        vector<int> pos(7);
        for (int i = 0; i < 7; i++)
            pos[o[i]] = i;
        for (int u = 0; u < 7; u++)
            for (int v : g[u])
                CHECA(pos[u] < pos[v]);
    }
}
#endif
