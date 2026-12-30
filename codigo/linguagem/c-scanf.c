// scanf e printf
// custo: O(n)
// uso: Conferir o formato de cada tipo.
#include "../base.h"

// >>>
int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;  // scanf devolve quantos itens leu
    long long soma = 0;
    for (int i = 0; i < n; i++) { long long x; scanf("%lld", &x); soma += x; }
    char c, nome[100];
    scanf(" %c", &c);                              // o espaço antes de %c pula o '\n' pendente
    scanf(" %99[^\n]", nome);                      // resto da linha (até 99 chars), com espaços
    double d;
    scanf("%lf", &d);                              // double: %lf no scanf
    printf("%lld %c [%s] %.3f\n", soma, c, nome, d);  // ...e %f no printf
    return 0;
}
// <<<
/* entrada
2
10 20
x
ana maria
2.5
saida
30 x [ana maria] 2.500
*/
