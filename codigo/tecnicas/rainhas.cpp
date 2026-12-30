// N rainhas: backtracking com poda
// custo: muito menor que O(n!)
// uso: Molde de busca com restrições guardadas em máscara.
#include "../base.h"

// >>>
int n;
ll rainhas(int linha = 0, int col = 0, int d1 = 0, int d2 = 0) {
    if (linha == n) return 1;
    ll total = 0;
    int livres = ~(col | d1 | d2) & ((1 << n) - 1);  // poda: só colunas possíveis
    while (livres) {
        int b = livres & -livres;                    // menor coluna livre
        livres ^= b;
        total += rainhas(linha + 1, col | b, (d1 | b) << 1, (d2 | b) >> 1);
    }
    return total;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    ll esperado[] = {1, 1, 0, 0, 2, 10, 4, 40, 92, 352};
    for (n = 1; n < 10; n++)
        CHECA(rainhas() == esperado[n]);
}
#endif
