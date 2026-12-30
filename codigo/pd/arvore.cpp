// PD em árvore: conjunto independente
// custo: O(n)
// uso: Escolher vértices sem pegar dois vizinhos.
#include "../base.h"
#include "../grafos/arvore-basica.cpp"

// >>>
ll independente(const vector<vector<int>> &g, const vector<ll> &w) {  // peso máximo
    Arvore a(g);
    vector<ll> sem(g.size(), 0), com = w;         // melhor da subárvore sem v / com v
    for (size_t i = a.ordem.size(); --i > 0; ) {  // filhos antes dos pais
        int v = a.ordem[i], p = a.pai[v];
        sem[p] += max(sem[v], com[v]);            // p fora: o filho faz o que quiser
        com[p] += sem[v];                         // p dentro: o filho fica fora
    }
    return max(sem[0], com[0]);
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 200; t++) {
        int n = (int)sorteia(1, 10);
        vector<vector<int>> g(n);
        vector<ll> w(n);
        for (ll& x : w)
            x = sorteia(-3, 9);
        for (int i = 1; i < n; i++) {
            int p = (int)sorteia(0, i - 1);
            g[i].push_back(p);
            g[p].push_back(i);
        }
        ll b = 0;
        for (int m = 0; m < (1 << n); m++) {
            ll s = 0;
            bool ok = true;
            for (int u = 0; u < n; u++)
                if (m >> u & 1) {
                    s += w[u];
                    for (int v : g[u])
                        ok &= !(m >> v & 1);
                }
            if (ok)
                b = max(b, s);
        }
        CHECA(independente(g, w) == b);
    }
}
#endif
