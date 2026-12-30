// malloc, calloc e free
// custo: O(1) a O(n)
// uso: Vetor cujo tamanho só se sabe na execução.
#include "../base.h"

// >>>
void demo_alloc(int n) {
    int *a = malloc(n * sizeof *a);  // n ints, LIXO dentro
    int *b = calloc(n, sizeof *b);   // n ints ZERADOS (calloc(qtd, tam))
    if (a == NULL || b == NULL) {    // falhou (raro em CP, obrigatório em prova)
        fprintf(stderr, "sem memoria\n");
        exit(1);
    }
    for (int i = 0; i < n; i++) a[i] = i * i;  // usa como vetor normal
    free(a);                                   // devolve; a vira "pendurado"
    a = NULL;                                  // boa prática: evita usar de novo sem querer
    free(b);
    free(NULL);                                // é permitido e não faz nada
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    demo_alloc(10);
}
#endif
