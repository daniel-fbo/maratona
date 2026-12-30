// Passagem por referência
// custo: O(1)
// uso: Função que altera variáveis de quem chama.
#include "../base.h"

// >>>
void troca(int *a, int *b) {      // recebe endereços
    int t = *a; *a = *b; *b = t;  // mexe nos originais
}

void minmax(const int *v, int n, int *mn, int *mx) {  // mn e mx são "saídas"
    *mn = *mx = v[0];
    for (int i = 1; i < n; i++) {
        if (v[i] < *mn) *mn = v[i];
        if (v[i] > *mx) *mx = v[i];
    }
}

// uso: troca(&x, &y);   int lo, hi; minmax(v, n, &lo, &hi);
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    int x = 1, y = 2, lo, hi, v[] = {4, -1, 9};
    troca(&x, &y);
    minmax(v, 3, &lo, &hi);
    CHECA(x == 2 && y == 1 && lo == -1 && hi == 9);
}
#endif
