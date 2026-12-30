// Lista de adjacência
// custo: O(n + m)
// uso: Quase tudo: BFS, DFS, Dijkstra, Prim.
#include "../base.h"

// >>>
int n, m;
vector<vector<int>> g;             // g[u] = vizinhos de u
vector<vector<pair<int, ll>>> gw;  // gw[u] = {(v, peso)}

void le_grafo(istream &in, bool dirigido) {
    in >> n >> m;
    g.assign(n, {});  // assign: limpa entre casos de teste
    gw.assign(n, {});
    for (int i = 0; i < m; i++) {
        int u, v; ll w;
        in >> u >> v >> w;
        u--, v--;  // entrada 1-indexada -> 0-indexada
        g[u].push_back(v);
        gw[u].push_back({v, w});
        if (!dirigido) { g[v].push_back(u); gw[v].push_back({u, w}); }
    }
}

// percorrer: for (int v : g[u]) ...      for (auto [v, w] : gw[u]) ...
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    istringstream e("3 2\n1 2 5\n2 3 7");
    le_grafo(e, false);
    CHECA(g[1] == vector<int>({0, 2}) && gw[2][0] == make_pair(1, 7LL));
}
#endif
