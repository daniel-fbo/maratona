// Árvore binária de busca
// custo: O(altura), até O(n)
// uso: Prova; a base de todas as outras.
#include "../base.h"
extern "C" const char *__asan_default_options() { return "detect_leaks=0"; }

// >>>
struct ABB {
    struct No { int k; No *l = nullptr, *r = nullptr; No(int k) : k(k) {} };
    No *raiz = nullptr;
    No *ins(No *t, int k) {
        if (!t) return new No(k);                // lugar vago: cria aqui
        if (k < t->k) t->l = ins(t->l, k);
        else if (k > t->k) t->r = ins(t->r, k);  // igual: ignora
        return t;                                // devolve a raiz da subárvore
    }
    No *rem(No *t, int k) {
        if (!t) return nullptr;
        if (k < t->k) t->l = rem(t->l, k);
        else if (k > t->k) t->r = rem(t->r, k);
        else {
            if (!t->l || !t->r) {  // 0 ou 1 filho: o filho sobe
                No *f = t->l ? t->l : t->r;
                delete t;
                return f;
            }
            No *s = t->r;
            while (s->l) s = s->l;  // sucessor = mínimo da direita
            t->k = s->k;            // copia e remove o sucessor
            t->r = rem(t->r, s->k);
        }
        return t;
    }
    bool contem(int k) const {
        No *t = raiz;
        while (t && t->k != k) t = k < t->k ? t->l : t->r;
        return t;
    }
    int sucessor(int k) const {                    // menor chave > k, ou INT_MAX
        int c = INT_MAX;
        for (No *t = raiz; t; ) {
            if (k < t->k) { c = t->k; t = t->l; }  // t serve; tenta um menor
            else t = t->r;
        }
        return c;
    }
    int altura(No *t) const { return t ? 1 + max(altura(t->l), altura(t->r)) : -1; }
    void emordem(No *t, vector<int> &out) const {
        if (!t) return;
        emordem(t->l, out); out.push_back(t->k); emordem(t->r, out);
    }
    void insere(int k) { raiz = ins(raiz, k); }
    void remove(int k) { raiz = rem(raiz, k); }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    ABB s;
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
        auto u = b.upper_bound(y);
        CHECA(s.sucessor(y) == (u == b.end() ? INT_MAX : *u));
    }
    vector<int> o;
    s.emordem(s.raiz, o);
    CHECA(o == vector<int>(b.begin(), b.end()));
}
#endif
