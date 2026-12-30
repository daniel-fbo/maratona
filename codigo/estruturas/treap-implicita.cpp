// Treap implícita
// custo: O(log n) esperado
// uso: Inverter, cortar e colar trechos de um vetor.
#include "../base.h"
extern "C" const char *__asan_default_options() { return "detect_leaks=0"; }

// >>>
struct Seq {  // vetor com cortar, colar e inverter
    struct No {
        ll v, soma;
        unsigned pri;
        int sz = 1;
        bool inv = false;
        No *l = nullptr, *r = nullptr;
    };
    No *raiz = nullptr;
    mt19937 rng{777};
    static int sz(No *t) { return t ? t->sz : 0; }
    static ll soma(No *t) { return t ? t->soma : 0; }
    static void desce(No *t) {  // aplica a inversão pendente
        if (!t || !t->inv) return;
        swap(t->l, t->r);
        for (No *f : {t->l, t->r}) if (f) f->inv ^= 1;
        t->inv = false;
    }
    static void upd(No *t) {
        t->sz = 1 + sz(t->l) + sz(t->r);
        t->soma = t->v + soma(t->l) + soma(t->r);
    }
    static void split(No *t, int k, No *&a, No *&b) {  // a = k primeiros, b = resto
        if (!t) { a = b = nullptr; return; }
        desce(t);
        if (sz(t->l) < k) { split(t->r, k - sz(t->l) - 1, t->r, b); a = t; }
        else { split(t->l, k, a, t->l); b = t; }
        upd(t);
    }
    static No *merge(No *a, No *b) {
        if (!a || !b) return a ? a : b;
        desce(a); desce(b);
        if (a->pri > b->pri) { a->r = merge(a->r, b); upd(a); return a; }
        b->l = merge(a, b->l); upd(b); return b;
    }
    void push_back(ll x) { raiz = merge(raiz, new No{x, x, (unsigned)rng()}); }
    template <class F> void em(int l, int r, F f) {  // f recebe a treap de [l, r]
        No *a, *m, *b;
        split(raiz, l, a, m); split(m, r - l + 1, m, b);
        f(m);
        raiz = merge(merge(a, m), b);
    }
    void inverte(int l, int r) { em(l, r, [](No *t) { t->inv ^= 1; }); }
    ll soma(int l, int r) { ll s = 0; em(l, r, [&](No *t) { s = soma(t); }); return s; }
    void move_para_fim(int l, int r) {  // recorta [l, r] e cola no fim
        No *a, *m, *b;
        split(raiz, l, a, m); split(m, r - l + 1, m, b);
        raiz = merge(merge(a, b), m);
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    Seq s;
    vector<ll> v;
    for (int i = 0; i < 30; i++) {
        ll x = sorteia(-9, 9);
        s.push_back(x);
        v.push_back(x);
    }
    for (int t = 0; t < 3000; t++) {
        int l = (int)sorteia(0, 29), r = (int)sorteia(l, 29);
        if (t % 3 == 0) {
            s.inverte(l, r);
            reverse(v.begin() + l, v.begin() + r + 1);
        } else if (t % 3 == 1) {
            s.move_para_fim(l, r);
            rotate(v.begin() + l, v.begin() + r + 1, v.end());
        } else
            CHECA(s.soma(l, r) == accumulate(v.begin() + l, v.begin() + r + 1, 0LL));
    }
}
#endif
