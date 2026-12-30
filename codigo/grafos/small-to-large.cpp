// Small to large: distintos na subárvore
// custo: O(n log² n)
// uso: Juntar conjuntos dos filhos sem estourar o tempo.
#include "../base.h"
#include "arvore-basica.cpp"

// >>>
vector<int> cores_distintas(const vector<vector<int>> &g, const vector<int> &cor) {
    Arvore a(g);
    int n = g.size();
    vector<set<int>> s(n);
    vector<int> r(n);
    for (int i = n - 1; i >= 0; i--) {  // filhos antes dos pais
        int v = a.ordem[i], p = a.pai[v];
        s[v].insert(cor[v]);
        r[v] = s[v].size();
        if (p == -1) continue;
        if (s[p].size() < s[v].size()) swap(s[p], s[v]);  // o menor entra no maior
        s[p].insert(s[v].begin(), s[v].end());
    }
    return r;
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
        auto c = teste::vetor(n, 1, 5);
        auto r = cores_distintas(g, c);
        for (int v = 0; v < n; v++) {
            set<int> s;
            for (int u = 0; u < n; u++)
                if (d[0][u] == d[0][v] + d[v][u])
                    s.insert(c[u]);
            CHECA(r[v] == (int)s.size());
        }
    }
}
#endif
