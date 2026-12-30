// Pontes e articulações
// custo: O(n + m)
// uso: Aresta ou vértice cuja remoção desconecta o grafo.
#include "../base.h"

// >>>
struct Pontes {
    vector<vector<pair<int, int>>> g;  // (vizinho, id da aresta)
    vector<int> tin, low;
    vector<bool> art;                  // art[u] = u é articulação
    vector<int> pontes;                // ids das arestas que são pontes
    int t = 0, m = 0;
    Pontes(int n) : g(n), tin(n, -1), low(n), art(n, false) {}
    void add(int u, int v) { g[u].push_back({v, m}); g[v].push_back({u, m++}); }
    void dfs(int u, int vem) {  // vem = id da aresta usada para chegar
        tin[u] = low[u] = t++;
        int filhos = 0;
        for (auto [v, id] : g[u]) {
            if (id == vem) continue;  // pelo ID: aceita arestas paralelas
            if (tin[v] != -1) { low[u] = min(low[u], tin[v]); continue; }
            dfs(v, id);
            low[u] = min(low[u], low[v]);
            if (low[v] > tin[u]) pontes.push_back(id);  // v não volta nem até u
            if (vem != -1 && low[v] >= tin[u]) art[u] = true;  // v não passa por cima de u
            filhos++;
        }
        if (vem == -1 && filhos > 1) art[u] = true;  // regra da raiz
    }
    void resolve() { for (int u = 0; u < (int)g.size(); u++) if (tin[u] == -1) dfs(u, -1); }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 300; t++) {
        int n = 7, m = (int)sorteia(3, 9);
        vector<pair<int, int>> e;
        Pontes p(n);
        while ((int)e.size() < m) {
            int a = (int)sorteia(0, n - 1), b = (int)sorteia(0, n - 1);
            if (a != b)
                e.push_back({a, b}), p.add(a, b);
        }
        auto conta = [&](int semE, int semV) {
            vector<int> c(n);
            iota(c.begin(), c.end(), 0);
            for (int i = 0; i < m; i++)
                if (i != semE && e[i].first != semV && e[i].second != semV) {
                    int x = c[e[i].first], y = c[e[i].second];
                    for (int& z : c)
                        if (z == x)
                            z = y;
                }
            set<int> s;
            for (int i = 0; i < n; i++)
                if (i != semV)
                    s.insert(c[i]);
            return (int)s.size();
        };
        p.resolve();
        set<int> s(p.pontes.begin(), p.pontes.end());
        int base = conta(-1, -1);
        for (int i = 0; i < m; i++)
            CHECA((conta(i, -1) > base) == (s.count(i) > 0));
        for (int v = 0; v < n; v++)
            CHECA((conta(-1, v) > base) == p.art[v]);
    }
}
#endif
