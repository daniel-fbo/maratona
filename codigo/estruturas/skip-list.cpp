// Skip list
// custo: O(log n) esperado
// uso: Conjunto ordenado só com listas; alternativa à árvore balanceada.
#include "../base.h"

// >>>
struct SkipList {
    static const int MAXL = 20;  // suficiente para ~10^6 elementos
    struct No { int val; vector<No *> prox; No(int v, int l) : val(v), prox(l, nullptr) {} };
    No cab{INT_MIN, MAXL};       // cabeça com todos os níveis
    int nivel = 1;               // níveis em uso
    mt19937 rng{42};
    int sorteia() { int l = 1; while (l < MAXL && (rng() & 1)) l++; return l; }
    // preenche 'upd[i]' = último nó do nível i com valor < x (onde ligar/desligar)
    No *procura(int x, No **upd) {
        No *p = &cab;
        for (int i = nivel - 1; i >= 0; i--) {  // do nível mais alto para baixo
            while (p->prox[i] && p->prox[i]->val < x) p = p->prox[i];  // anda na via
            upd[i] = p;                         // desce a partir daqui
        }
        return p->prox[0];  // candidato (1º >= x)
    }
    bool contem(int x) { No *upd[MAXL]; No *q = procura(x, upd); return q && q->val == x; }
    void insere(int x) {
        No *upd[MAXL];
        No *q = procura(x, upd);
        if (q && q->val == x) return;                   // conjunto: sem repetidos
        int l = sorteia();
        for (int i = nivel; i < l; i++) upd[i] = &cab;  // níveis novos começam na cabeça
        nivel = max(nivel, l);
        No *nv = new No(x, l);
        for (int i = 0; i < l; i++) {                   // liga em cada nível, como numa lista
            nv->prox[i] = upd[i]->prox[i];
            upd[i]->prox[i] = nv;
        }
    }
    bool remove(int x) {
        No *upd[MAXL];
        No *q = procura(x, upd);
        if (!q || q->val != x) return false;
        for (int i = 0; i < nivel; i++)
            if (upd[i]->prox[i] == q) upd[i]->prox[i] = q->prox[i];  // pula q
        delete q;
        while (nivel > 1 && !cab.prox[nivel - 1]) nivel--;
        return true;
    }
    ~SkipList() { No *p = cab.prox[0]; while (p) { No *t = p->prox[0]; delete p; p = t; } }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    SkipList s;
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
