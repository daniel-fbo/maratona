// Segment tree persistente: k-ésimo do intervalo
// custo: O(log n) por consulta, O(n log n) de memória
// uso: k-ésimo menor de [l, r] sem updates; consultar versões antigas.
#include "../base.h"

// >>>
struct Persistente {
    struct No { int e, d, qtd; };
    vector<No> t = {{0, 0, 0}};               // nó 0 = vazio
    vector<int> raiz = {0}, vals;             // raiz[i] = versão com os i primeiros
    int insere(int p, int l, int r, int x) {  // copia só o caminho: O(log n) nós
        No novo = t[p];
        novo.qtd++;
        if (l < r) {
            int m = (l + r) / 2;
            if (x <= m) novo.e = insere(novo.e, l, m, x);
            else novo.d = insere(novo.d, m + 1, r, x);
        }
        t.push_back(novo);
        return (int)t.size() - 1;
    }
    Persistente(const vector<int> &v) : vals(v) {
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        for (int x : v) {
            int i = lower_bound(vals.begin(), vals.end(), x) - vals.begin();
            raiz.push_back(insere(raiz.back(), 0, (int)vals.size() - 1, i));
        }
    }
    int kesimo(int l, int r, int k) const {  // k-ésimo (desde 0) de v[l..r]
        int a = raiz[l], b = raiz[r + 1], lo = 0, hi = (int)vals.size() - 1;
        while (lo < hi) {
            // versão r+1 menos versão l
            int m = (lo + hi) / 2, esq = t[t[b].e].qtd - t[t[a].e].qtd;
            if (k < esq) { a = t[a].e; b = t[b].e; hi = m; }
            else { k -= esq; a = t[a].d; b = t[b].d; lo = m + 1; }
        }
        return vals[lo];
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 60; t++) {
        auto v = teste::vetor((int)sorteia(1, 25), -20, 20);
        Persistente p(v);
        for (int q = 0; q < 40; q++) {
            int l = (int)sorteia(0, (int)v.size() - 1),
                r = (int)sorteia(l, (int)v.size() - 1), k = (int)sorteia(0, r - l);
            vector<int> w(v.begin() + l, v.begin() + r + 1);
            sort(w.begin(), w.end());
            CHECA(p.kesimo(l, r, k) == w[k]);
        }
    }
}
#endif
