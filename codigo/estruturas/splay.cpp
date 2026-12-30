// Splay
// custo: O(log n) amortizado
// uso: Acessos repetidos aos mesmos elementos.
#include "../base.h"
extern "C" const char *__asan_default_options() { return "detect_leaks=0"; }

// >>>
struct Splay {
    struct No { int k; No *l = nullptr, *r = nullptr; No(int k) : k(k) {} };
    No *raiz = nullptr;
    static No *rotDir(No *x) { No *y = x->l; x->l = y->r; y->r = x; return y; }
    static No *rotEsq(No *x) { No *y = x->r; x->r = y->l; y->l = x; return y; }
    static No *splay(No *t, int k) {  // leva k (ou o último nó visitado) para a raiz
        if (!t || t->k == k) return t;
        if (k < t->k) {
            if (!t->l) return t;
            if (k < t->l->k) {         // zig-zig: esquerda-esquerda
                t->l->l = splay(t->l->l, k);
                t = rotDir(t);
            } else if (k > t->l->k) {  // zig-zag: esquerda-direita
                t->l->r = splay(t->l->r, k);
                if (t->l->r) t->l = rotEsq(t->l);
            }
            return t->l ? rotDir(t) : t;  // último zig
        } else {                          // espelho
            if (!t->r) return t;
            if (k > t->r->k) { t->r->r = splay(t->r->r, k); t = rotEsq(t);
            } else if (k < t->r->k) {
                t->r->l = splay(t->r->l, k);
                if (t->r->l) t->r = rotDir(t->r);
            }
            return t->r ? rotEsq(t) : t;
        }
    }
    bool contem(int k) { raiz = splay(raiz, k); return raiz && raiz->k == k; }
    void insere(int k) {
        raiz = splay(raiz, k);  // vizinho de k na raiz
        if (raiz && raiz->k == k) return;
        No *n = new No(k);
        if (raiz) {
            // raiz vira filho direito
            if (k < raiz->k) { n->r = raiz; n->l = raiz->l; raiz->l = nullptr; }
            else { n->l = raiz; n->r = raiz->r; raiz->r = nullptr; }
        }
        raiz = n;
    }
    void remove(int k) {
        raiz = splay(raiz, k);
        if (!raiz || raiz->k != k) return;
        No *l = raiz->l, *r = raiz->r;
        delete raiz;
        if (!l) raiz = r;
        // maior da esquerda vira raiz (sem filho direito)
        else { raiz = splay(l, k); raiz->r = r; }
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    Splay s;
    set<int> b;
    for (int t = 0; t < 6000; t++) {
        int x = (int)sorteia(0, 200);
        if (sorteia(0, 2)) {
            s.insere(x);
            b.insert(x);
        } else {
            s.remove(x);
            b.erase(x);
        }
        int y = (int)sorteia(0, 200);
        CHECA(s.contem(y) == (b.count(y) > 0));
    }
}
#endif
