// Rubro-negra esquerdista
// custo: O(log n)
// uso: Rubro-negra com menos código.
#include "../base.h"
extern "C" const char *__asan_default_options() { return "detect_leaks=0"; }

// >>>
struct LLRB {
    struct No { int k; bool red = true; No *l = nullptr, *r = nullptr; No(int k) : k(k) {} };
    No *raiz = nullptr;
    static bool V(No *x) { return x && x->red; }  // NULL é preto
    static No *rotEsq(No *h) {
        No *x = h->r;
        h->r = x->l;
        x->l = h;
        x->red = h->red;
        h->red = true;
        return x;
    }
    static No *rotDir(No *h) {
        No *x = h->l;
        h->l = x->r;
        x->r = h;
        x->red = h->red;
        h->red = true;
        return x;
    }
    static void flip(No *h) {
        h->red = !h->red;
        h->l->red = !h->l->red;
        h->r->red = !h->r->red;
    }
    static No *conserta(No *h) {                   // os 3 casos, nesta ordem
        if (V(h->r) && !V(h->l)) h = rotEsq(h);    // vermelho à direita
        if (V(h->l) && V(h->l->l)) h = rotDir(h);  // dois vermelhos seguidos
        if (V(h->l) && V(h->r)) flip(h);           // 4-nó: divide, "meio" sobe
        return h;
    }
    No *ins(No *h, int k) {
        if (!h) return new No(k);
        if (k < h->k) h->l = ins(h->l, k);
        else if (k > h->k) h->r = ins(h->r, k);
        return conserta(h);
    }
    static No *moveVermEsq(No *h) {  // garante vermelho em h->l ou h->l->l
        flip(h);
        // pega emprestado do irmão
        if (V(h->r->l)) { h->r = rotDir(h->r); h = rotEsq(h); flip(h); }
        return h;
    }
    static No *moveVermDir(No *h) {
        flip(h);
        if (V(h->l->l)) { h = rotDir(h); flip(h); }
        return h;
    }
    static No *remMin(No *h) {
        if (!h->l) { delete h; return nullptr; }
        if (!V(h->l) && !V(h->l->l)) h = moveVermEsq(h);
        h->l = remMin(h->l);
        return conserta(h);
    }
    No *rem(No *h, int k) {  // pressupõe k na árvore
        if (k < h->k) {
            if (!V(h->l) && !V(h->l->l)) h = moveVermEsq(h);
            h->l = rem(h->l, k);
        } else {
            if (V(h->l)) h = rotDir(h);  // inclina para a direita
            if (k == h->k && !h->r) { delete h; return nullptr; }  // folha (na visão 2-3)
            if (!V(h->r) && !V(h->r->l)) h = moveVermDir(h);
            if (k == h->k) {
                No *m = h->r; while (m->l) m = m->l;
                h->k = m->k;  // troca pelo sucessor
                h->r = remMin(h->r);
            } else h->r = rem(h->r, k);
        }
        return conserta(h);
    }
    bool contem(int k) const {
        No *t = raiz;
        while (t && t->k != k) t = k < t->k ? t->l : t->r;
        return t;
    }
    void insere(int k) { raiz = ins(raiz, k); raiz->red = false; }
    void remove(int k) {
        if (!contem(k)) return;
        if (!V(raiz->l) && !V(raiz->r)) raiz->red = true;  // raiz 2-nó: pinta para descer
        raiz = rem(raiz, k);
        if (raiz) raiz->red = false;
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    LLRB s;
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
