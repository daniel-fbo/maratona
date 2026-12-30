// Divisores
// custo: O(√n)
// uso: Listar divisores de um número até uns 10¹².
#include "../base.h"

// >>>
vector<ll> divisores(ll n) {  // O(√n)
    vector<ll> d;
    for (ll i = 1; i * i <= n; i++)
        if (n % i == 0) { d.push_back(i); if (i != n / i) d.push_back(n / i); }  // par (i, n/i)
    sort(d.begin(), d.end());
    return d;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (ll n = 1; n < 400; n++) {
        vector<ll> b;
        for (ll d = 1; d <= n; d++)
            if (n % d == 0)
                b.push_back(d);
        CHECA(divisores(n) == b);
    }
}
#endif
