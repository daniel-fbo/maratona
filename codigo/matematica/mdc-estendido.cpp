// MDC estendido, inverso e equação diofantina
// custo: O(log n)
// uso: Resolver a*x + b*y = c; inverso com módulo não primo.
#include "../base.h"

// >>>
ll mdc_ext(ll a, ll b, ll &x, ll &y) {  // a*x + b*y = mdc(a, b)
    if (b == 0) { x = 1; y = 0; return a; }
    ll x1, y1, g = mdc_ext(b, a % b, x1, y1);
    x = y1; y = x1 - (a / b) * y1;
    return g;
}

ll inverso(ll a, ll m) {  // -1 se mdc(a, m) != 1
    ll x, y;
    if (mdc_ext((a % m + m) % m, m, x, y) != 1) return -1;
    return (x % m + m) % m;
}

bool diofantina(ll a, ll b, ll c, ll &x, ll &y) {  // uma solução de a*x + b*y = c
    ll g = mdc_ext(a, b, x, y);
    if (c % g) return false;                       // só tem solução se o mdc divide c
    x *= c / g; y *= c / g;
    return true;                                   // as outras: x + k*(b/g), y - k*(a/g)
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (ll a = 1; a < 30; a++)
        for (ll b = 1; b < 30; b++) {
            ll x, y;
            CHECA(mdc_ext(a, b, x, y) == gcd(a, b) && a * x + b * y == gcd(a, b));
            ll i = inverso(a, b + 1);
            CHECA(gcd(a, b + 1) == 1 ? a * i % (b + 1) == 1 % (b + 1) : i == -1);
            for (ll c : {0, 1, 6, 35}) {
                bool ok = diofantina(a, b, c, x, y);
                CHECA(ok == (c % gcd(a, b) == 0));
                if (ok)
                    CHECA(a * x + b * y == c);
            }
        }
}
#endif
