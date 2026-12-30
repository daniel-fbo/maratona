// Lista dupla com sentinela
// custo: O(1) em nó conhecido
// uso: Remover do meio sem procurar; base do LRU.
#include "../base.h"

// >>>
struct ListaD {
    struct No { int val; No *ant, *prox; };
    No s;                              // sentinela: s.prox = 1º, s.ant = último
    int n = 0;
    ListaD() { s.ant = s.prox = &s; }  // vazia aponta para si
    ~ListaD() { while (n) remove(s.prox); }
    No *insere_antes(No *p, int x) {   // TODA inserção vira esta
        No *nv = new No{x, p->ant, p};
        p->ant->prox = nv;             // quem vinha antes de p aponta para nv
        p->ant = nv;                   // p aponta de volta para nv
        n++;
        return nv;
    }
    void remove(No *p) {  // O(1): os vizinhos se ligam
        p->ant->prox = p->prox;
        p->prox->ant = p->ant;
        delete p; n--;
    }
    No *push_front(int x) { return insere_antes(s.prox, x); }
    No *push_back(int x) {  return insere_antes(&s, x); }  // antes da sentinela = fim
    void move_para_frente(No *p) {                         // usado no LRU: O(1), sem alocar
        p->ant->prox = p->prox; p->prox->ant = p->ant;     // desliga
        p->prox = s.prox; p->ant = &s;                     // religa no início
        s.prox->ant = p; s.prox = p;
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    ListaD l;
    auto* a = l.push_back(1);
    l.push_back(2);
    auto* c = l.push_back(3);
    l.move_para_frente(c);
    CHECA(l.s.prox->val == 3 && l.s.ant->val == 2);
    l.remove(a);
    CHECA(l.s.prox->prox->val == 2 && l.n == 2);
}
#endif
