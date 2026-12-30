// Fatoração e função φ
// custo: O(√n)
// uso: Expoentes dos primos; quantos são coprimos com n.
#include "../base.h"

// >>>
vector<pair<ll, int>> fatora(ll n) {  // {(primo, expoente)}
    vector<pair<ll, int>> f;
    for (ll p = 2; p * p <= n; p++) {
        int e = 0;
        while (n % p == 0) { n /= p; e++; }
        if (e) f.push_back({p, e});
    }
    if (n > 1) f.push_back({n, 1});  // sobrou um primo maior que a raiz
    return f;
}

ll phi(ll n) {  // quantos em 1..n são coprimos com n
    ll r = n;
    for (auto [p, e] : fatora(n)) r -= r / p;
    return r;
}

// nº de divisores = produto de (e + 1); soma = produto de (p^(e+1) - 1) / (p - 1)
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (ll n = 1; n < 500; n++) {
        ll r = 1, c = 0, q = 1, dv = 0;
        for (auto [p, e] : fatora(n)) {
            q *= e + 1;
            for (int i = 0; i < e; i++)
                r *= p;
        }
        for (ll k = 1; k <= n; k++)
            c += gcd(k, n) == 1, dv += n % k == 0;
        CHECA(r == n && phi(n) == c && q == dv);
    }
}
#endif
