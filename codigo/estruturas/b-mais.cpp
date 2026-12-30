// B+ tree
// custo: O(log n) + tamanho do intervalo
// uso: Prova de banco de dados: consulta de intervalo pelas folhas.
#include "../base.h"
extern "C" const char *__asan_default_options() { return "detect_leaks=0"; }

// >>>
struct BPlus {
    static const int MAXK = 4;  // máximo de chaves por nó
    struct No { bool folha = true; vector<int> k; vector<No *> c; No *prox = nullptr; };
    No *raiz = new No();
    // insere em n; se n dividir, devolve true com a separadora 'sep' e o novo nó 'dir'
    bool ins(No *n, int x, int &sep, No *&dir) {
        if (n->folha) {
            auto it = lower_bound(n->k.begin(), n->k.end(), x);
            if (it != n->k.end() && *it == x) return false;  // repetido
            n->k.insert(it, x);
            if ((int)n->k.size() <= MAXK) return false;
            dir = new No();  // divide a folha ao meio
            int m = n->k.size() / 2;
            dir->k.assign(n->k.begin() + m, n->k.end());
            n->k.resize(m);
            dir->prox = n->prox; n->prox = dir;  // mantém a lista ligada das folhas
            sep = dir->k[0];                     // na folha, a separadora é COPIADA para cima
            return true;
        }
        // filho i: [k[i-1], k[i])
        int i = upper_bound(n->k.begin(), n->k.end(), x) - n->k.begin();
        int s; No *d;
        if (!ins(n->c[i], x, s, d)) return false;
        n->k.insert(n->k.begin() + i, s);
        n->c.insert(n->c.begin() + i + 1, d);
        if ((int)n->k.size() <= MAXK) return false;
        dir = new No(); dir->folha = false;  // divide nó interno
        int m = n->k.size() / 2;
        sep = n->k[m];                       // no interno, a do meio SOBE (não fica)
        dir->k.assign(n->k.begin() + m + 1, n->k.end());
        dir->c.assign(n->c.begin() + m + 1, n->c.end());
        n->k.resize(m); n->c.resize(m + 1);
        return true;
    }
    void insere(int x) {
        int s; No *d;
        if (ins(raiz, x, s, d)) {
            No *r = new No(); r->folha = false;
            r->k = {s}; r->c = {raiz, d};
            raiz = r;
        }
    }
    No *folhaDe(int x) const {  // desce até a folha onde x estaria
        No *n = raiz;
        while (!n->folha) n = n->c[upper_bound(n->k.begin(), n->k.end(), x) - n->k.begin()];
        return n;
    }
    bool contem(int x) const {
        No *f = folhaDe(x);
        return binary_search(f->k.begin(), f->k.end(), x);
    }
    vector<int> intervalo(int a, int b) const {   // todas as chaves em [a, b], em ordem
        vector<int> r;
        for (No *f = folhaDe(a); f; f = f->prox)  // anda pelas folhas
            for (int x : f->k) {
                if (x > b) return r;
                if (x >= a) r.push_back(x);
            }
        return r;
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    BPlus s;
    set<int> b;
    for (int t = 0; t < 4000; t++) {
        int x = (int)sorteia(0, 1500);
        s.insere(x);
        b.insert(x);
        int y = (int)sorteia(0, 1500);
        CHECA(s.contem(y) == (b.count(y) > 0));
    }
    for (int t = 0; t < 300; t++) {
        int l = (int)sorteia(0, 1500), r = (int)sorteia(l, 1500);
        CHECA(s.intervalo(l, r) == vector<int>(b.lower_bound(l), b.upper_bound(r)));
    }
}
#endif
