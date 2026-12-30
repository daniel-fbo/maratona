// Leitura rápida em C
// custo: O(n)
// uso: Mais de 10⁶ números.
#include "../base.h"

// >>>
static char buf[1 << 16];  // 64 KB
static size_t blen = 0, bpos = 0;

static int gc(void) {    // próximo byte da entrada (ou -1 no fim)
    if (bpos == blen) {  // buffer acabou: recarrega
        blen = fread(buf, 1, sizeof buf, stdin);
        bpos = 0;
        if (blen == 0) return -1;
    }
    return buf[bpos++];
}

static int read_int(long long *out) {           // devolve 0 no fim da entrada
    int c = gc();
    while (c != '-' && (c < '0' || c > '9')) {  // pula brancos e lixo
        if (c == -1) return 0;
        c = gc();
    }
    int neg = (c == '-');
    if (neg) c = gc();
    long long x = 0;
    for (; c >= '0' && c <= '9'; c = gc()) x = x * 10 + (c - '0');  // monta o número
    *out = neg ? -x : x;
    return 1;
}

// uso: long long x; while (read_int(&x)) { ... }
int main(void) {
    long long x, soma = 0;
    while (read_int(&x)) soma += x;
    printf("%lld\n", soma);
}
// <<<
/* entrada
5 -3 10
saida
12
*/
