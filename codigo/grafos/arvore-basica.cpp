// Pais, tamanhos e ordem sem recursão
// custo: O(n)
// uso: Percorrer árvore com 10⁵ ou mais vértices sem estourar a pilha.
#include "../base.h"

// >>>
struct Arvore {
    vector<int> pai, prof, tam, ordem;               // ordem: todo pai antes dos filhos
    Arvore(const vector<vector<int>> &g, int raiz = 0)
            : pai(g.size(), -1), prof(g.size(), 0), tam(g.size(), 1) {
        ordem = {raiz};
        for (size_t i = 0; i < ordem.size(); i++) {  // o vetor cresce enquanto anda: é a fila
            int u = ordem[i];
            for (int v : g[u])
                if (v != pai[u]) {
                    pai[v] = u;
                    prof[v] = prof[u] + 1;
                    ordem.push_back(v);
                }
        }
        for (size_t i = ordem.size(); --i > 0; )  // de baixo para cima
            tam[pai[ordem[i]]] += tam[ordem[i]];
    }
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
        Arvore a(g);
        CHECA((int)a.ordem.size() == n && a.tam[0] == n);
        for (int v = 0; v < n; v++) {
            CHECA(a.prof[v] == d[0][v]);
            int s = 0;
            for (int u = 0; u < n; u++)
                s += d[0][u] == d[0][v] + d[v][u];
            CHECA(a.tam[v] == s);
        }
    }
}
#endif
