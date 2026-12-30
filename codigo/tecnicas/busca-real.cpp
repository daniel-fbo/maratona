// Busca em real e busca ternária
// custo: O(100 * custo)
// uso: Resposta com casas decimais; mínimo de função que desce e depois sobe.
// cuidado: A ternária quebra se a função tem trechos planos fora do mínimo.
#include "../base.h"

// >>>
template <class F> double busca_real(double lo, double hi, F ok) {  // ok é F..F V..V
    for (int it = 0; it < 100; it++) {  // número fixo de voltas, sem eps
        double m = (lo + hi) / 2;
        if (ok(m)) hi = m; else lo = m;
    }
    return hi;
}

template <class F> double ternaria(double lo, double hi, F f) {  // mínimo de f
    for (int it = 0; it < 200; it++) {
        double a = lo + (hi - lo) / 3, b = hi - (hi - lo) / 3;
        if (f(a) < f(b)) hi = b; else lo = a;
    }
    return (lo + hi) / 2;
}

template <class F> ll ternaria_int(ll lo, ll hi, F f) {  // mínimo de f em inteiros
    while (lo < hi) {
        ll m = lo + (hi - lo) / 2;
        if (f(m) <= f(m + 1)) hi = m; else lo = m + 1;
    }
    return lo;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    CHECA(fabs(busca_real(0, 10, [](double x) { return x * x >= 2; }) - sqrt(2)) < 1e-9);
    CHECA(fabs(ternaria(-10, 10, [](double x) { return (x - 3) * (x - 3); }) - 3) < 1e-6);
    CHECA(ternaria_int(-100, 100, [](ll x) { return (x + 7) * (x + 7); }) == -7);
}
#endif
