// Primeiro e último verdadeiro
// custo: O(log n)
// uso: Um molde para cada direção, sem laço infinito.
// cuidado: No molde do último, sem o +1 no meio o laço nunca termina.
#include "../base.h"

// >>>
// F F F V V V: menor x em [lo, hi] com ok(x); devolve hi + 1 se nenhum servir
template <class F> ll primeiro(ll lo, ll hi, F ok) {
    hi++;
    while (lo < hi) {
        ll m = lo + (hi - lo) / 2;  // arredonda para baixo
        if (ok(m)) hi = m; else lo = m + 1;
    }
    return lo;
}

// V V V F F F: maior x em [lo, hi] com ok(x); devolve lo - 1 se nenhum servir
template <class F> ll ultimo(ll lo, ll hi, F ok) {
    lo--;
    while (lo < hi) {
        ll m = lo + (hi - lo + 1) / 2;  // arredonda para CIMA
        if (ok(m)) lo = m; else hi = m - 1;
    }
    return lo;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (ll k = -3; k <= 13; k++) {
        CHECA(primeiro(0, 10, [&](ll x) { return x >= k; }) == min(max(k, 0LL), 11LL));
        CHECA(ultimo(0, 10, [&](ll x) { return x <= k; }) == max(min(k, 10LL), -1LL));
    }
}
#endif
