// AVL
// custo: O(log n)
// uso: Balanceada pela altura; prova de rotações.
#include "../base.h"
extern "C" const char *__asan_default_options() { return "detect_leaks=0"; }

// >>>
struct AVL {
    struct No { int k, h = 0; No *l = nullptr, *r = nullptr; No(int k) : k(k) {} };
    No *raiz = nullptr;
    static int h(No *t) { return t ? t->h : -1; }
    static void atualiza(No *t) { t->h = 1 + max(h(t->l), h(t->r)); }
    static int fb(No *t) { return h(t->l) - h(t->r); }  // fator de balanço
    static No *rotDir(No *y) {                          // y com filho esquerdo pesado
        No *x = y->l;
        y->l = x->r; x->r = y;                          // x sobe, y vira filho direito
        atualiza(y); atualiza(x);                       // y primeiro (agora está embaixo)
        return x;
    }
    static No *rotEsq(No *x) {
        No *y = x->r;
        x->r = y->l; y->l = x;
        atualiza(x); atualiza(y);
        return y;
    }
    static No *balanceia(No *t) {
        atualiza(t);
        if (fb(t) > 1) {                            // pesado à esquerda
            if (fb(t->l) < 0) t->l = rotEsq(t->l);  // caso LR vira LL
            return rotDir(t);
        }
        if (fb(t) < -1) {                           // pesado à direita
            if (fb(t->r) > 0) t->r = rotDir(t->r);  // caso RL vira RR
            return rotEsq(t);
        }
        return t;
    }
    No *ins(No *t, int k) {
        if (!t) return new No(k);
        if (k < t->k) t->l = ins(t->l, k);
        else if (k > t->k) t->r = ins(t->r, k);
        else return t;
        return balanceia(t);  // conserta na volta
    }
    No *rem(No *t, int k) {
        if (!t) return nullptr;
        if (k < t->k) t->l = rem(t->l, k);
        else if (k > t->k) t->r = rem(t->r, k);
        else {
            if (!t->l || !t->r) { No *f = t->l ? t->l : t->r; delete t; return f; }
            No *s = t->r;
            while (s->l) s = s->l;
            t->k = s->k;
            t->r = rem(t->r, s->k);
        }
        return balanceia(t);
    }
    void insere(int k) { raiz = ins(raiz, k); }
    void remove(int k) { raiz = rem(raiz, k); }
    bool contem(int k) const {
        No *t = raiz;
        while (t && t->k != k) t = k < t->k ? t->l : t->r;
        return t;
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    AVL s;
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
        if (s.raiz)
            CHECA(abs(AVL::fb(s.raiz)) <= 1);
    }
}
#endif
