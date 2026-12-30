// Diâmetro da árvore
// custo: O(n)
// uso: Os dois vértices mais distantes.
#include "../base.h"

// >>>
pair<int, int> mais_longe(const vector<vector<int>> &g, int s) {  // (distância, vértice)
    vector<int> d(g.size(), -1), fila = {s};
    d[s] = 0;
    for (size_t i = 0; i < fila.size(); i++)
        for (int v : g[fila[i]]) if (d[v] == -1) { d[v] = d[fila[i]] + 1; fila.push_back(v); }
    return {d[fila.back()], fila.back()};  // a BFS termina num dos mais distantes
}

int diametro(const vector<vector<int>> &g) {
    int a = mais_longe(g, 0).second;  // o mais longe de qualquer vértice é uma ponta
    return mais_longe(g, a).first;
}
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
        int b = 0;
        for (auto& l : d)
            b = max(b, *max_element(l.begin(), l.end()));
        CHECA(diametro(g) == b);
    }
}
#endif
