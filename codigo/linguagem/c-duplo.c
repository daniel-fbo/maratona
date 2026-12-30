// Ponteiro duplo
// custo: O(1)
// uso: Função que muda o ponteiro de quem chama: cabeça de lista, vetor alocado.
// cuidado: Recebendo no *cabeca, só a cópia local muda e a lista continua vazia.
#include "../base.h"

// >>>
typedef struct no { int val; struct no *prox; } no;

void push_front(no **cabeca, int x) {  // cabeca = endereço do ponteiro do main
    no *n = malloc(sizeof *n);         // sizeof *n: não repete o tipo (menos erro)
    n->val = x;
    n->prox = *cabeca;                 // novo aponta para a cabeça antiga
    *cabeca = n;                       // altera o ponteiro LÁ do main
}

void cria_vetor(int **v, int n) {  // "devolve" um vetor alocado pelo parâmetro
    *v = calloc(n, sizeof **v);    // *v é o int* de quem chamou
}

void libera_lista(no **cabeca) {
    while (*cabeca) {
        no *t = *cabeca;
        *cabeca = t->prox;  // avança a cabeça
        free(t);
    }  // no fim, a cabeça de quem chamou vira NULL
}

// uso: no *L = NULL; push_front(&L, 3);  int *v; cria_vetor(&v, n); ... free(v);
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    no* L = NULL;
    push_front(&L, 3);
    push_front(&L, 5);
    CHECA(L->val == 5 && L->prox->val == 3);
    libera_lista(&L);
    CHECA(L == NULL);
    int* v;
    cria_vetor(&v, 4);
    CHECA(v[3] == 0);
    free(v);
}
#endif
