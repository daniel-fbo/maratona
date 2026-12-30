// Heap de Fibonacci
// custo: O(1) amortizado; extrair O(log n)
// uso: Teoria: Dijkstra em O(m + n log n).
#include "../base.h"
extern "C" const char *__asan_default_options() { return "detect_leaks=0"; }

// >>>
struct FibHeap {
    struct No {
        ll k; int val, grau = 0; bool marca = false;
        No *pai = nullptr, *filho = nullptr, *l = nullptr, *r = nullptr;
    };
    No *mn = nullptr; int n = 0;
    void poe_raiz(No *x) {  // insere x na lista de raízes (circular)
        x->pai = nullptr; x->marca = false;
        if (!mn) { mn = x; x->l = x->r = x; return; }
        x->r = mn->r; x->l = mn; mn->r->l = x; mn->r = x;
        if (x->k < mn->k) mn = x;
    }
    No *insere(ll k, int val) { No *x = new No{k, val}; poe_raiz(x); n++; return x; }  // O(1)
    static void liga(No *y, No *x) {  // y vira filho de x
        y->pai = x; y->marca = false;
        if (!x->filho) { x->filho = y; y->l = y->r = y; }
        else { y->r = x->filho->r; y->l = x->filho; x->filho->r->l = y; x->filho->r = y; }
        x->grau++;
    }
    No *extrai_min() {  // devolve o nó mínimo (quem chama dá delete)
        No *z = mn;
        if (!z) return nullptr;
        vector<No *> raizes;
        for (No *x = z->r; x != z; x = x->r) raizes.push_back(x);  // outras raízes
        if (z->filho) {  // filhos de z viram raízes
            No *c = z->filho;
            do { raizes.push_back(c); c = c->r; } while (c != z->filho);
        }
        mn = nullptr; n--;
        vector<No *> A(64, nullptr);  // A[d] = raiz de grau d
        for (No *w : raizes) {        // consolidação: une graus iguais
            No *x = w; x->pai = nullptr;
            int d = x->grau;
            while (A[d]) {
                No *y = A[d];
                if (y->k < x->k) swap(x, y);  // menor chave fica em cima
                liga(y, x);
                A[d++] = nullptr;
            }
            A[d] = x;
        }
        for (No *x : A) if (x) poe_raiz(x);  // reconstrói a lista de raízes
        return z;
    }
    void corta(No *x, No *y) {  // tira x dos filhos de y
        if (x->r == x) y->filho = nullptr;
        else { if (y->filho == x) y->filho = x->r; x->l->r = x->r; x->r->l = x->l; }
        y->grau--;
        poe_raiz(x);
    }
    void diminui_chave(No *x, ll k) {  // O(1) amortizado; pressupõe k <= x->k
        x->k = k;
        No *y = x->pai;
        if (y && x->k < y->k) {
            corta(x, y);
            No *z = y;
            while (z->pai) {                                // cortes em cascata
                if (!z->marca) { z->marca = true; break; }  // 1º filho perdido: só marca
                No *pz = z->pai;
                corta(z, pz);                               // 2º filho perdido: corta também...
                z = pz;                                     // ...e continua no avô
            }
        }
        if (x->k < mn->k) mn = x;
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    FibHeap h;
    vector<FibHeap::No*> nos;
    multiset<pair<ll, int>> m;
    for (int t = 0; t < 4000; t++) {
        int k = (int)sorteia(0, 3);
        if (k < 2 || m.empty()) {
            ll x = sorteia(0, 9999);
            nos.push_back(h.insere(x, (int)nos.size()));
            m.insert({x, (int)nos.size() - 1});
        } else if (k == 2) {
            auto* z = h.extrai_min();
            CHECA(z->k == m.begin()->first);
            m.erase(m.find({z->k, z->val}));
        } else {
            auto it = next(m.begin(), sorteia(0, (int)m.size() - 1));
            auto [x, i] = *it;
            ll y = sorteia(0, x);
            m.erase(it);
            m.insert({y, i});
            h.diminui_chave(nos[i], y);
        }
    }
}
#endif
