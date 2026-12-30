// Matriz dinâmica
// custo: O(l * c)
// uso: Linhas alocadas à parte, ou um bloco só (mais rápido).
#include "../base.h"

// >>>
int **mat_cria(int l, int c) {
    int **m = malloc(l * sizeof *m);   // l ponteiros (as linhas)
    for (int i = 0; i < l; i++)
        m[i] = calloc(c, sizeof **m);  // cada linha: c ints zerados
    return m;
}

void mat_libera(int **m, int l) {
    for (int i = 0; i < l; i++) free(m[i]);  // primeiro as linhas...
    free(m);                                 // ...depois o vetor de ponteiros
}

// uso: int **m = mat_cria(n, k); m[i][j] = 5; mat_libera(m, n);
int *mat1_cria(int l, int c) { return calloc((size_t)l * c, sizeof(int)); }
#define AT(m, c, i, j) ((m)[(size_t)(i) * (c) + (j)])  // AT(m, c, i, j) = elemento (i, j)

int **mat2_cria(int l, int c) {
    int **m = malloc(l * sizeof *m);                    // ponteiros das linhas
    int *bloco = calloc((size_t)l * c, sizeof *bloco);  // todos os dados juntos
    for (int i = 0; i < l; i++)
        m[i] = bloco + (size_t)i * c;                   // linha i começa em bloco + i*c
    return m;
}

void mat2_libera(int **m) { free(m[0]); free(m); }  // m[0] é o início do bloco
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    int** m = mat_cria(3, 4);
    m[2][3] = 5;
    CHECA(m[0][0] == 0 && m[2][3] == 5);
    mat_libera(m, 3);
    int* u = mat1_cria(3, 4);
    AT(u, 4, 2, 3) = 7;
    CHECA(u[11] == 7);
    free(u);
    int** k = mat2_cria(3, 4);
    k[1][2] = 9;
    CHECA(k[0][6] == 9);
    mat2_libera(k);
}
#endif
