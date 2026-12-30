// Teorema chinês do resto
// custo: O(k log M)
// uso: x com resto r1 por m1, r2 por m2, ...
#include "../base.h"
#include "mdc-estendido.cpp"

// >>>
// junta x = r1 (mod m1) com x = r2 (mod m2); devolve {r, mmc} ou {-1, -1}
pair<ll, ll> crt(ll r1, ll m1, ll r2, ll m2) {
    ll p, q, g = mdc_ext(m1, m2, p, q);
    if ((r2 - r1) % g) return {-1, -1};  // restos incompatíveis
    ll m = m1 / g * m2;
    ll k = (__int128)(r2 - r1) / g * p % (m2 / g);
    ll r = (r1 + (__int128)m1 * k) % m;
    return {(r + m) % m, m};
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (ll a = 1; a < 16; a++)
        for (ll b = 1; b < 16; b++)
            for (ll r = 0; r < a; r++)
                for (ll s = 0; s < b; s++) {
                    ll x = 0, l = lcm(a, b);
                    while (x < l && (x % a != r || x % b != s))
                        x++;
                    auto [q, w] = crt(r, a, s, b);
                    if (x == l)
                        CHECA(q == -1);
                    else
                        CHECA(q == x && w == l);
                }
}
#endif
