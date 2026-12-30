// Lista simplesmente encadeada
// custo: O(1) na cabeça, O(n) para achar
// uso: Questão de prova ou entrevista: inverter, achar o meio.
#include "../base.h"

// >>>
struct ListaS {
    struct No { int val; No *prox; };
    No *cab = nullptr, *cauda = nullptr;
    int n = 0;
    ~ListaS() { while (cab) pop_front(); }
    void push_front(int x) {
        cab = new No{x, cab};     // novo aponta para a antiga cabeça
        if (!cauda) cauda = cab;  // lista estava vazia
        n++;
    }
    void push_back(int x) {
        No *nv = new No{x, nullptr};
        if (cauda) cauda->prox = nv; else cab = nv;  // liga no fim (ou vira o único)
        cauda = nv; n++;
    }
    int pop_front() {               // pressupõe n > 0
        No *t = cab; int x = t->val;
        cab = cab->prox;
        if (!cab) cauda = nullptr;  // ficou vazia
        delete t; n--;
        return x;
    }
    void insere_depois(No *p, int x) {  // O(1) se já tem o nó
        p->prox = new No{x, p->prox};
        if (p == cauda) cauda = p->prox;
        n++;
    }
    bool remove(int x) {  // 1ª ocorrência; truque do No** (faixa 01)
        No **pp = &cab, *ant = nullptr;
        while (*pp && (*pp)->val != x) { ant = *pp; pp = &(*pp)->prox; }
        if (!*pp) return false;
        No *t = *pp;
        *pp = t->prox;  // religa pulando t
        if (t == cauda) cauda = ant;
        delete t; n--;
        return true;
    }
    void inverte() {  // clássico de entrevista: 3 ponteiros
        No *ant = nullptr, *cur = cab;
        cauda = cab;
        while (cur) {
            No *prox = cur->prox;   // guarda o resto
            cur->prox = ant;        // vira a seta
            ant = cur; cur = prox;  // anda
        }
        cab = ant;
    }
    No *meio() {  // lebre e tartaruga: O(n), uma passada
        No *lento = cab, *rapido = cab;
        while (rapido && rapido->prox) { lento = lento->prox; rapido = rapido->prox->prox; }
        return lento;
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    ListaS l;
    for (int x : {2, 3, 4, 5})
        l.push_back(x);
    l.push_front(1);
    CHECA(l.meio()->val == 3);
    l.inverte();
    CHECA(l.cab->val == 5 && l.cauda->val == 1);
    CHECA(l.remove(1) && l.cauda->val == 2 && !l.remove(9));
    l.insere_depois(l.cauda, 7);
    CHECA(l.cauda->val == 7 && l.n == 5 && l.pop_front() == 5);
}
#endif
