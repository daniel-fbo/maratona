// void * e bsearch
// custo: O(log n)
// uso: Trocar ou buscar em vetor de qualquer tipo.
#include "../base.h"

// >>>
void troca_gen(void *a, void *b, size_t tam) {
    unsigned char tmp[64];  // buffer (tam <= 64 aqui)
    memcpy(tmp, a, tam);    // copia bytes, não importa o tipo
    memcpy(a, b, tam);
    memcpy(b, tmp, tam);
}

int cmp_i(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

// bsearch: devolve ponteiro para o elemento ou NULL; o vetor TEM que estar ordenado
int existe(const int *v, int n, int x) {
    return bsearch(&x, v, n, sizeof *v, cmp_i) != NULL;  // &x: a chave também vai como ponteiro
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    double a = 1, b = 2;
    troca_gen(&a, &b, sizeof a);
    CHECA(a == 2 && b == 1);
    int v[] = {1, 4, 9};
    CHECA(existe(v, 3, 4) && !existe(v, 3, 5));
}
#endif
