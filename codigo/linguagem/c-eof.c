// Ler até acabar
// custo: O(n)
// uso: O enunciado não diz quantos casos vêm.
#include "../base.h"

// >>>
int main(void) {
    int a, b, casos = 0;
    while (scanf("%d %d", &a, &b) == 2) {  // para quando não consegue ler 2 números
        printf("%d\n", a + b);
        casos++;
    }
    // outras formas:
    // char linha[1 << 16];  while (fgets(linha, sizeof linha, stdin)) { ... }
    // int c;                while ((c = getchar()) != EOF) { ... }  // char a char
    return casos == 3 ? 0 : 1;
}
// <<<
/* entrada
1 2
3 4
5 6
saida
3
7
11
*/
