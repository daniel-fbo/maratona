// Treap com split e merge
// custo: O(log n) esperado
// uso: Conjunto com k-ésimo e posição, sem PBDS.
#include "../base.h"
extern "C" const char *__asan_default_options() { return "detect_leaks=0"; }

// >>>
struct Treap {
    struct No {
        int k, pri, sz = 1;
        No *l = nullptr, *r = nullptr;
        No(int k, int p) : k(k), pri(p) {}
    };
    No *raiz = nullptr;
    mt19937 rng{777};
    static int sz(No *t) { return t ? t->sz : 0; }
    static void upd(No *t) { if (t) t->sz = 1 + sz(t->l) + sz(t->r); }
    static void split(No *t, int k, No *&a, No *&b) {      // a: chaves < k; b: chaves >= k
        if (!t) { a = b = nullptr; return; }
        if (t->k < k) { split(t->r, k, t->r, b); a = t; }  // t e sua esquerda ficam em a
        else { split(t->l, k, a, t->l); b = t; }
        upd(t);
    }
    static No *merge(No *a, No *b) {  // maior prioridade vira raiz
        if (!a || !b) return a ? a : b;
        if (a->pri > b->pri) { a->r = merge(a->r, b); upd(a); return a; }
        b->l = merge(a, b->l); upd(b); return b;
    }
    bool contem(int k) const {
        No *t = raiz;
        while (t && t->k != k) t = k < t->k ? t->l : t->r;
        return t;
    }
    void insere(int k) {
        if (contem(k)) return;
        No *a, *b;
        split(raiz, k, a, b);
        raiz = merge(merge(a, new No(k, rng())), b);  // a + novo + b
    }
    void remove(int k) {
        No *a, *m, *b;
        split(raiz, k, a, b);   // a < k <= b
        split(b, k + 1, m, b);  // m = {k} (se existir)
        delete m;
        raiz = merge(a, b);
    }
    int kesimo(int i) const {  // i-ésima menor (0-based)
        No *t = raiz;
        while (true) {
            int e = sz(t->l);
            if (i < e) t = t->l;
            else if (i == e) return t->k;
            else { i -= e + 1; t = t->r; }
        }
    }
    int rank(int k) const {  // quantas chaves < k
        int r = 0;
        for (No *t = raiz; t; )
            if (t->k < k) { r += sz(t->l) + 1; t = t->r; } else t = t->l;
        return r;
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    Treap s;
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
        CHECA(s.rank(y) == distance(b.begin(), b.lower_bound(y)));
        if (!b.empty()) {
            int k = (int)sorteia(0, (int)b.size() - 1);
            CHECA(s.kesimo(k) == *next(b.begin(), k));
        }
    }
}
#endif
