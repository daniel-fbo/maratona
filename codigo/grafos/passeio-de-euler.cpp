// Subárvore vira intervalo
// custo: O(n)
// uso: Consultas em subárvore com Fenwick ou segment tree.
#include "../base.h"

// >>>
struct Euler {  // subárvore de v = posições [ini[v], fim[v])
    vector<int> ini, fim;
    Euler(const vector<vector<int>> &g, int raiz = 0) : ini(g.size()), fim(g.size()) {
        int t = 0;
        vector<array<int, 3>> pilha = {{raiz, -1, 0}};  // vértice, pai, próximo vizinho
        ini[raiz] = t++;
        while (!pilha.empty()) {
            auto &[u, p, i] = pilha.back();
            if (i == (int)g[u].size()) { fim[u] = t; pilha.pop_back(); continue; }
            int v = g[u][i++];
            if (v == p) continue;
            ini[v] = t++;
            pilha.push_back({v, u, 0});
        }
    }
    bool ancestral(int a, int b) const { return ini[a] <= ini[b] && fim[b] <= fim[a]; }
};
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
        Euler e(g);
        for (int a = 0; a < n; a++) {
            int s = 0;
            for (int b = 0; b < n; b++) {
                bool x = d[0][b] == d[0][a] + d[a][b];
                s += x;
                CHECA(e.ancestral(a, b) == x &&
                      (e.ini[b] >= e.ini[a] && e.ini[b] < e.fim[a]) == x);
            }
            CHECA(e.fim[a] - e.ini[a] == s);
        }
    }
}
#endif
