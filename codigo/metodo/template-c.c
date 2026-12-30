// Template em C
// custo: O(1)
// uso: Começar uma questão em C, com leitura rápida e comparador prontos.
#include "../base.h"

// >>>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef long long ll;
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

static ll le(void) {                     // lê um inteiro, inclusive negativo
    int c = getchar();
    while (c != '-' && (c < '0' || c > '9')) c = getchar();
    bool neg = c == '-';
    if (neg) c = getchar();
    ll x = 0;
    for (; c >= '0' && c <= '9'; c = getchar()) x = x * 10 + (c - '0');
    return neg ? -x : x;
}
static int cmp(const void *a, const void *b) {
    ll x = *(const ll *)a, y = *(const ll *)b;
    return (x > y) - (x < y);
}

int main(void) {
    int n = (int)le();
    ll *v = malloc(n * sizeof *v);
    for (int i = 0; i < n; i++) v[i] = le();
    qsort(v, n, sizeof *v, cmp);
    for (int i = 0; i < n; i++) printf("%lld ", v[i]);
    printf("\n%lld\n", MAX(v[0], MIN(v[n - 1], 5)));
    free(v);
    return 0;
}
// <<<
/* entrada
4
9 -3 7 1
saida
-3 1 7 9 
5
*/
