// Primo e fatoração até 10¹⁸
// custo: O(log³ n); O(n^(1/4))
// uso: Testar ou fatorar um número enorme.
#include "../base.h"

// >>>
typedef unsigned long long ull;
ull mulmod(ull a, ull b, ull m) { return (__uint128_t)a * b % m; }
ull potmod(ull b, ull e, ull m) {
    ull r = 1;
    for (b %= m; e; e >>= 1, b = mulmod(b, b, m)) if (e & 1) r = mulmod(r, b, m);
    return r;
}

bool primo(ull n) {  // Miller-Rabin, exato até 2^64
    if (n < 2) return false;
    for (ull p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) if (n % p == 0) return n == p;
    ull d = n - 1;
    int s = 0;
    while (d % 2 == 0) { d /= 2; s++; }
    for (ull a : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        ull x = potmod(a, d, n);
        bool ok = x == 1 || x == n - 1;
        for (int i = 1; i < s && !ok; i++) { x = mulmod(x, x, n); ok = x == n - 1; }
        if (!ok) return false;
    }
    return true;
}

ull rho(ull n) {  // um divisor próprio de n composto
    if (n % 2 == 0) return 2;
    for (ull c = 1; ; c++) {
        ull x = 2, y = 2, d = 1;
        while (d == 1) {
            x = (mulmod(x, x, n) + c) % n;
            y = (mulmod(y, y, n) + c) % n;
            y = (mulmod(y, y, n) + c) % n;
            d = __gcd(x > y ? x - y : y - x, n);
        }
        if (d != n) return d;  // d == n: azar, troca o c
    }
}

void fatora(ull n, vector<ull> &f) {  // primos com repetição, fora de ordem
    if (n == 1) return;
    if (primo(n)) { f.push_back(n); return; }
    ull d = rho(n);
    fatora(d, f); fatora(n / d, f);
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (ull n = 0; n < 3000; n++) {
        bool b = n > 1;
        for (ull d = 2; d * d <= n; d++)
            b &= n % d != 0;
        CHECA(primo(n) == b);
        if (n) {
            vector<ull> f;
            fatora(n, f);
            ull r = 1;
            for (ull p : f) {
                CHECA(primo(p));
                r *= p;
            }
            CHECA(r == n);
        }
    }
    CHECA(primo(1000000007) && primo(999999999999999989ULL) && !primo(3215031751ULL));
    vector<ull> f;
    fatora(1000000007ULL * 998244353ULL, f);
    sort(f.begin(), f.end());
    CHECA(f == vector<ull>({998244353ULL, 1000000007ULL}));
}
#endif
