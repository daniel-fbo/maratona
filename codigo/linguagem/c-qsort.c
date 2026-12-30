// Ponteiro para função e qsort
// custo: O(n log n)
// uso: Ordenar em C com critério próprio.
// cuidado: return x - y estoura perto de 2³¹ e ordena errado.
#include "../base.h"

// >>>
int cmp_int(const void *a, const void *b) {        // qsort entrega ponteiros genéricos
    int x = *(const int *)a, y = *(const int *)b;  // converte e lê
    return (x > y) - (x < y);                      // -1, 0, 1 (sem overflow de x - y!)
}

typedef struct { int x, y; } ponto;
int cmp_ponto(const void *a, const void *b) {  // ordena por x, desempata por y decrescente
    const ponto *p = a, *q = b;
    if (p->x != q->x) return (p->x > q->x) - (p->x < q->x);
    return (q->y > p->y) - (q->y < p->y);
}

int cmp_str(const void *a, const void *b) {  // vetor de char*: recebe char**
    return strcmp(*(char *const *)a, *(char *const *)b);
}

typedef int (*binop)(int, int);  // tipo "função que recebe 2 int e devolve int"
int soma2(int a, int b) { return a + b; }
int mult2(int a, int b) { return a * b; }
binop ops[] = { soma2, mult2 };  // ops[1](3, 4) == 12
// uso: qsort(v, n, sizeof v[0], cmp_int);   qsort(pts, n, sizeof(ponto), cmp_ponto);
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    int v[] = {3, INT_MIN, INT_MAX, 0};
    qsort(v, 4, sizeof v[0], cmp_int);
    CHECA(v[0] == INT_MIN && v[3] == INT_MAX);
    ponto p[] = {{1, 2}, {0, 5}, {1, 7}};
    qsort(p, 3, sizeof p[0], cmp_ponto);
    CHECA(p[0].x == 0 && p[1].y == 7);
    char* s[] = {"b", "a"};
    qsort(s, 2, sizeof s[0], cmp_str);
    CHECA(*s[0] == 'a');
    CHECA(ops[1](3, 4) == 12 && ops[0](3, 4) == 7);
}
#endif
