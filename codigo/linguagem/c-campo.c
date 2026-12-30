// Andar com o endereço do campo
// custo: O(n)
// uso: Remover ou inserir em lista sem tratar o primeiro nó à parte.
#include "../base.h"
typedef struct no { int val; struct no *prox; } no;

// >>>
void remove_val(no **pp, int x) {  // pp começa em &cabeca
    while (*pp && (*pp)->val != x)
        pp = &(*pp)->prox;         // passa a apontar para o campo prox do nó atual
    if (*pp) {                     // achou: *pp é o nó a remover
        no *t = *pp;
        *pp = t->prox;             // religa: serve para o 1º nó e para o meio
        free(t);
    }
}

void insere_ordenado(no **pp, int x) {
    while (*pp && (*pp)->val < x) pp = &(*pp)->prox;  // acha o lugar
    no *n = malloc(sizeof *n);
    n->val = x; n->prox = *pp;               // novo aponta para quem estava ali
    *pp = n;                                 // e quem apontava para lá agora aponta para o novo
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    no* L = NULL;
    int v[] = {5, 1, 9, 3};
    for (int i = 0; i < 4; i++)
        insere_ordenado(&L, v[i]);
    remove_val(&L, 1);
    remove_val(&L, 9);
    remove_val(&L, 7);
    CHECA(L->val == 3 && L->prox->val == 5 && L->prox->prox == NULL);
    remove_val(&L, 3);
    remove_val(&L, 5);
    CHECA(L == NULL);
}
#endif
