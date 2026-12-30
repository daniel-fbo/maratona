// Rubro-negra
// custo: O(log n)
// uso: É a árvore do set e do map; prova.
#include "../base.h"
extern "C" const char *__asan_default_options() { return "detect_leaks=0"; }

// >>>
struct RB {
    struct No { int k; bool red; No *l, *r, *p; };
    No *NIL, *raiz;
    RB() {
        NIL = new No{0, false, nullptr, nullptr, nullptr};
        NIL->l = NIL->r = NIL->p = NIL;
        raiz = NIL;
    }
    void rotEsq(No *x) {
        No *y = x->r;
        x->r = y->l; if (y->l != NIL) y->l->p = x;  // subárvore do meio troca de pai
        y->p = x->p;                                // y ocupa o lugar de x
        if (x->p == NIL) raiz = y; else if (x == x->p->l) x->p->l = y; else x->p->r = y;
        y->l = x; x->p = y;
    }
    void rotDir(No *x) {  // espelho
        No *y = x->l;
        x->l = y->r; if (y->r != NIL) y->r->p = x;
        y->p = x->p;
        if (x->p == NIL) raiz = y; else if (x == x->p->r) x->p->r = y; else x->p->l = y;
        y->r = x; x->p = y;
    }
    No *busca(int k) const {
        No *t = raiz;
        while (t != NIL && t->k != k) t = k < t->k ? t->l : t->r;
        return t;
    }
    void insere(int k) {
        No *y = NIL, *x = raiz;
        while (x != NIL) { y = x; if (k == x->k) return; x = k < x->k ? x->l : x->r; }  // desce
        No *z = new No{k, true, NIL, NIL, y};  // entra vermelho
        if (y == NIL) raiz = z; else if (k < y->k) y->l = z; else y->r = z;
        while (z->p->red) {                    // pai vermelho: viola a regra 4
            No *avo = z->p->p;
            if (z->p == avo->l) {
                No *tio = avo->r;
                if (tio->red) {  // caso 1: tio vermelho -> recolore e sobe
                    z->p->red = tio->red = false; avo->red = true; z = avo;
                } else {
                    if (z == z->p->r) { z = z->p; rotEsq(z); }  // caso 2: "joelho" vira caso 3
                    z->p->red = false; avo->red = true; rotDir(avo);  // caso 3: rotação no avô
                }
            } else {  // espelho (pai é filho direito)
                No *tio = avo->l;
                if (tio->red) { z->p->red = tio->red = false; avo->red = true; z = avo; }
                else {
                    if (z == z->p->l) { z = z->p; rotDir(z); }
                    z->p->red = false; avo->red = true; rotEsq(avo);
                }
            }
        }
        raiz->red = false;
    }
    void transplanta(No *u, No *v) {  // v ocupa o lugar de u
        if (u->p == NIL) raiz = v; else if (u == u->p->l) u->p->l = v; else u->p->r = v;
        v->p = u->p;                  // (vale até para v == NIL)
    }
    void remove(int k) {
        No *z = busca(k);
        if (z == NIL) return;
        No *y = z, *x;
        bool corOriginal = y->red;
        if (z->l == NIL) { x = z->r; transplanta(z, z->r); }
        else if (z->r == NIL) { x = z->l; transplanta(z, z->l); }
        else {
            y = z->r; while (y->l != NIL) y = y->l;  // sucessor
            corOriginal = y->red;
            x = y->r;
            if (y->p == z) x->p = y;
            else { transplanta(y, y->r); y->r = z->r; y->r->p = y; }
            transplanta(z, y); y->l = z->l; y->l->p = y; y->red = z->red;
        }
        delete z;
        if (corOriginal) return;        // tirou um vermelho: nada quebrou
        while (x != raiz && !x->red) {  // x carrega um "preto extra"
            if (x == x->p->l) {
                No *w = x->p->r;        // irmão
                // caso 1
                if (w->red) { w->red = false; x->p->red = true; rotEsq(x->p); w = x->p->r; }
                if (!w->l->red && !w->r->red) { w->red = true; x = x->p; }  // caso 2
                else {
                    // 3
                    if (!w->r->red) {
                        w->l->red = false;
                        w->red = true;
                        rotDir(w);
                        w = x->p->r;
                    }
                    // 4
                    w->red = x->p->red;
                    x->p->red = false;
                    w->r->red = false;
                    rotEsq(x->p);
                    x = raiz;
                }
            } else {  // espelho
                No *w = x->p->l;
                if (w->red) { w->red = false; x->p->red = true; rotDir(x->p); w = x->p->l; }
                if (!w->l->red && !w->r->red) { w->red = true; x = x->p; }
                else {
                    if (!w->l->red) {
                        w->r->red = false;
                        w->red = true;
                        rotEsq(w);
                        w = x->p->l;
                    }
                    w->red = x->p->red;
                    x->p->red = false;
                    w->l->red = false;
                    rotDir(x->p);
                    x = raiz;
                }
            }
        }
        x->red = false;
    }
    bool contem(int k) const { return busca(k) != NIL; }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    RB s;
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
        CHECA(!s.raiz->red);
    }
}
#endif
