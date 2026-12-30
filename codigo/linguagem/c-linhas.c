// Linha para números
// custo: O(n)
// uso: A quantidade de números por linha varia.
// cuidado: fgets logo depois de scanf lê só o resto da linha anterior: consuma o \n antes.
#include "../base.h"

// >>>
int main(void) {
    char linha[4096];
    fgets(linha, sizeof linha, stdin);          // lê até '\n' (inclui o '\n')
    linha[strcspn(linha, "\r\n")] = '\0';       // remove o '\n' (e '\r' de arquivos do Windows)
    int x, off, soma = 0;
    char *p = linha;
    while (sscanf(p, "%d%n", &x, &off) == 1) {  // %n = quantos chars foram consumidos
        soma += x;
        p += off;                               // avança na string
    }
    fgets(linha, sizeof linha, stdin);
    int palavras = 0;
    for (char *t = strtok(linha, " \n"); t; t = strtok(NULL, " \n"))  // quebra por espaços
        palavras++;                     // strtok ALTERA a string (põe '\0')
    printf("%d %d\n", soma, palavras);  // 108 3
    return 0;
}
// <<<
/* entrada
1 7 100
uma frase aqui
saida
108 3
*/
