// Árvore 2-3
// custo: O(log n)
// uso: Prova; a ideia por trás da rubro-negra.
#include "../base.h"
extern "C" const char *__asan_default_options() { return "detect_leaks=0"; }

// >>>
struct T23 {
    struct No {
        int n = 0, k[2];
        No *c[3] = {nullptr, nullptr, nullptr};
        bool folha() const { return !c[0]; }
    };
    No *raiz = nullptr;
    bool contem(int x) const {
        for (No *t = raiz; t; ) {
            int i = 0;
            while (i < t->n && x > t->k[i]) i++;  // acha a posição
            if (i < t->n && t->k[i] == x) return true;
            t = t->folha() ? nullptr : t->c[i];   // desce no filho i
        }
        return false;
    }
    // insere em t; se t dividir, devolve true com 'sobe' e o novo irmão direito 'dir'
    bool ins(No *t, int x, int &sobe, No *&dir) {
        int i = 0;
        while (i < t->n && x > t->k[i]) i++;
        if (i < t->n && t->k[i] == x) return false;  // repetido
        int keys[3], m = 0; No *ch[4]; int nc = 0;   // monta o nó "estourado" temporário
        if (t->folha()) {
            for (int j = 0; j < t->n; j++) { if (j == i) keys[m++] = x; keys[m++] = t->k[j]; }
            if (i == t->n) keys[m++] = x;
        } else {
            int s; No *d;
            if (!ins(t->c[i], x, s, d)) return false;  // filho absorveu: nada sobe
            for (int j = 0; j < t->n; j++) { if (j == i) keys[m++] = s; keys[m++] = t->k[j]; }
            if (i == t->n) keys[m++] = s;
            for (int j = 0; j <= t->n; j++) { ch[nc++] = t->c[j]; if (j == i) ch[nc++] = d; }
        }
        if (m <= 2) {  // coube: vira 2-nó ou 3-nó
            t->n = m;
            for (int j = 0; j < m; j++) t->k[j] = keys[j];
            for (int j = 0; j < nc; j++) t->c[j] = ch[j];
            return false;
        }
        dir = new No();                   // 3 chaves: divide
        t->n = 1; t->k[0] = keys[0];      // esquerda fica com a menor
        dir->n = 1; dir->k[0] = keys[2];  // direita com a maior
        sobe = keys[1];                   // a do meio sobe
        if (nc) { t->c[0] = ch[0]; t->c[1] = ch[1]; t->c[2] = nullptr;
                  dir->c[0] = ch[2]; dir->c[1] = ch[3]; }
        return true;
    }
    void insere(int x) {
        if (!raiz) { raiz = new No(); raiz->n = 1; raiz->k[0] = x; return; }
        int s; No *d;
        if (ins(raiz, x, s, d)) {  // raiz dividiu: árvore cresce 1 nível
            No *r = new No(); r->n = 1; r->k[0] = s; r->c[0] = raiz; r->c[1] = d;
            raiz = r;
        }
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    T23 s;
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
