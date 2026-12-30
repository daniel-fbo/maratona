// Saída rápida em C
// custo: O(n)
// uso: Imprimir 10⁶ linhas ou mais.
// cuidado: Não misture com printf sem descarregar o buffer antes.
#include "../base.h"

// >>>
static char obuf[1 << 16];
static size_t opos = 0;
static void flush_out(void) { fwrite(obuf, 1, opos, stdout); opos = 0; }
static void pc(char c) { if (opos == sizeof obuf) flush_out(); obuf[opos++] = c; }
static void write_ll(long long x) {
    char tmp[24]; int k = 0;
    if (x < 0) { pc('-'); x = -x; }
    do { tmp[k++] = (char)('0' + x % 10); x /= 10; } while (x);  // dígitos ao contrário
    while (k) pc(tmp[--k]);  // escreve na ordem certa
}

int main(void) {
    int T;
    scanf("%d", &T);
    for (int tc = 1; tc <= T; tc++) {  // numera os casos a partir de 1
        long long n; scanf("%lld", &n);
        const char *pre = "Case #";
        while (*pre) pc(*pre++);
        write_ll(tc); pc(':'); pc(' ');
        write_ll(n * (n + 1) / 2);  // resposta do caso
        pc('\n');
    }
    flush_out();  // NÃO esqueça: senão a saída fica no buffer
    return 0;
}
// <<<
/* entrada
2
3
10
saida
Case #1: 6
Case #2: 55
*/
