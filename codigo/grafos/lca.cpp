// LCA com binary lifting
// custo: O(n log n) para montar, O(log n) por consulta
// uso: Ancestral comum, k-ésimo ancestral, distância na árvore.
#include "../base.h"
#include "arvore-basica.cpp"

// >>>
struct LCA {
    int LOG = 1;
    vector<int> prof;
    vector<vector<int>> up;  // up[k][v] = ancestral 2^k acima
    LCA(const vector<vector<int>> &g, int raiz = 0) {
        Arvore a(g, raiz);
        int n = g.size();
        while ((1 << LOG) < n) LOG++;
        prof = a.prof;
        up.assign(LOG + 1, a.pai);
        up[0][raiz] = raiz;  // a raiz aponta para si
        for (int k = 1; k <= LOG; k++)
            for (int v = 0; v < n; v++) up[k][v] = up[k - 1][up[k - 1][v]];
    }
    int sobe(int v, int d) const {  // ancestral d níveis acima
        for (int k = 0; k <= LOG; k++) if (d >> k & 1) v = up[k][v];
        return v;
    }
    int lca(int a, int b) const {
        if (prof[a] < prof[b]) swap(a, b);
        a = sobe(a, prof[a] - prof[b]);  // mesmo nível
        if (a == b) return a;
        for (int k = LOG; k >= 0; k--)   // sobe enquanto são diferentes
            if (up[k][a] != up[k][b]) { a = up[k][a]; b = up[k][b]; }
        return up[0][a];
    }
    int dist(int a, int b) const { return prof[a] + prof[b] - 2 * prof[lca(a, b)]; }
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
        LCA l(g);
        for (int a = 0; a < n; a++)
            for (int b = 0; b < n; b++) {
                CHECA(l.dist(a, b) == d[a][b]);
                int c = l.lca(a, b);
                CHECA(d[0][a] == d[0][c] + d[c][a] && d[0][b] == d[0][c] + d[c][b]);
            }
    }
}
#endif
