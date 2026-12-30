// Leitura com fread
// custo: O(n)
// uso: Mais de 10⁶ números ou limite de tempo apertado.
#include "../base.h"

// >>>
static char buf[1 << 16];
inline int le_byte() {
    static size_t tam = 0, pos = 0;
    if (pos == tam) {
        tam = fread(buf, 1, sizeof buf, stdin);
        pos = 0;
        if (tam == 0) return -1;  // fim da entrada
    }
    return buf[pos++];
}

template <typename T> bool le(T &x) {  // false no fim da entrada
    int c = le_byte();
    while (c != '-' && (c < '0' || c > '9')) {
        if (c == -1) return false;
        c = le_byte();
    }
    bool neg = c == '-';
    if (neg) c = le_byte();
    for (x = 0; c >= '0' && c <= '9'; c = le_byte()) x = x * 10 + (c - '0');
    if (neg) x = -x;
    return true;
}

int main() {
    ll x, soma = 0;
    while (le(x)) soma += x;
    printf("%lld\n", soma);
}
// <<<
/* entrada
5 -3
10 -9000000000000000000
7
saida
-8999999999999999981
*/
