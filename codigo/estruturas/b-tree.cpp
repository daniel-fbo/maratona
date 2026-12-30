// B-tree
// custo: O(t * log_t n)
// uso: Prova de banco de dados: poucos acessos a disco.
#include "../base.h"
extern "C" const char *__asan_default_options() { return "detect_leaks=0"; }

// >>>
struct BTree {
    int t;  // grau mínimo (t = 2 é a árvore 2-3-4)
    struct No { vector<int> k; vector<No *> c; bool folha = true; };
    No *raiz;
    BTree(int t) : t(t), raiz(new No()) {}
    bool contem(int x) const {
        No *n = raiz;
        while (true) {
            // busca binária no nó
            int i = lower_bound(n->k.begin(), n->k.end(), x) - n->k.begin();
            if (i < (int)n->k.size() && n->k[i] == x) return true;
            if (n->folha) return false;
            n = n->c[i];
        }
    }
    void divideFilho(No *x, int i) {                // x->c[i] está cheio (2t-1 chaves)
        No *y = x->c[i], *z = new No();
        z->folha = y->folha;
        z->k.assign(y->k.begin() + t, y->k.end());  // t-1 maiores vão para z
        if (!y->folha) { z->c.assign(y->c.begin() + t, y->c.end()); y->c.resize(t); }
        int meio = y->k[t - 1];
        y->k.resize(t - 1);                         // t-1 menores ficam em y
        x->k.insert(x->k.begin() + i, meio);        // a do meio sobe para x
        x->c.insert(x->c.begin() + i + 1, z);
    }
    void insereNaoCheio(No *x, int k) {
        int i = upper_bound(x->k.begin(), x->k.end(), k) - x->k.begin();
        if (x->folha) { x->k.insert(x->k.begin() + i, k); return; }
        if ((int)x->c[i]->k.size() == 2 * t - 1) {  // filho cheio: divide ANTES de descer
            divideFilho(x, i);
            if (k > x->k[i]) i++;                   // decide para qual metade ir
        }
        insereNaoCheio(x->c[i], k);
    }
    void insere(int k) {
        if (contem(k)) return;
        if ((int)raiz->k.size() == 2 * t - 1) {  // raiz cheia: nova raiz (altura + 1)
            No *s = new No(); s->folha = false; s->c.push_back(raiz);
            raiz = s;
            divideFilho(s, 0);
        }
        insereNaoCheio(raiz, k);
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    BTree s(3);
    set<int> b;
    for (int t = 0; t < 4000; t++) {
        int x = (int)sorteia(0, 1500);
        s.insere(x);
        b.insert(x);
        int y = (int)sorteia(0, 1500);
        CHECA(s.contem(y) == (b.count(y) > 0));
    }
}
#endif
