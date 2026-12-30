// Potência e inverso modulares
// custo: O(log e)
// uso: Resposta "módulo 10⁹ + 7"; dividir com módulo.
// cuidado: O inverso por Fermat exige módulo primo e a não múltiplo dele.
#include "../base.h"

// >>>
const ll MOD = 1e9 + 7;
ll potmod(ll b, ll e, ll m = MOD) {  // b^e mod m em O(log e)
    ll r = 1 % m; b %= m; if (b < 0) b += m;
    for (; e > 0; e >>= 1, b = b * b % m)
        if (e & 1) r = r * b % m;    // bit ligado: multiplica
    return r;
}

ll inv(ll a) { return potmod(a, MOD - 2); }  // inverso mod primo (Fermat): a^(p-2)
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (ll b = 0; b < 20; b++) {
        ll r = 1;
        for (int e = 0; e < 12; e++, r = r * b % 97)
            CHECA(potmod(b, e, 97) == r);
    }
    for (ll a = 1; a < 50; a++)
        CHECA(a * inv(a) % MOD == 1);
    CHECA(potmod(5, 0, 1) == 0);
}
#endif
