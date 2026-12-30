// Vetor que cresce com realloc
// custo: O(1) amortizado
// uso: Guardar uma quantidade desconhecida de itens em C.
// cuidado: Depois do realloc, ponteiros antigos para dentro do bloco não valem: guarde índices.
#include "../base.h"

// >>>
typedef struct {
    int *dados;
    int n, cap;  // n = usados, cap = capacidade
} vec;

void vec_init(vec *v) { v->dados = NULL; v->n = v->cap = 0; }
void vec_push(vec *v, int x) {
    if (v->n == v->cap) {                              // cheio: dobra
        int nc = v->cap ? 2 * v->cap : 4;
        int *novo = realloc(v->dados, nc * sizeof *novo);  // realloc(NULL, ...) = malloc
        if (!novo) { free(v->dados); exit(1); }        // nunca faça p = realloc(p, ...) direto:
        v->dados = novo;                               // se falhar, perde o bloco antigo
        v->cap = nc;
    }
    v->dados[v->n++] = x;  // grava e avança
}

int  vec_pop(vec *v) { return v->dados[--v->n]; }  // pressupõe n > 0
void vec_free(vec *v) { free(v->dados); vec_init(v); }
// uso: vec v; vec_init(&v); while (scanf("%d", &x) == 1) vec_push(&v, x); ... vec_free(&v);
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    vec v;
    vec_init(&v);
    for (int i = 0; i < 1000; i++)
        vec_push(&v, i);
    CHECA(v.n == 1000 && vec_pop(&v) == 999 && v.dados[500] == 500);
    vec_free(&v);
}
#endif
