// Combinações módulo p
// custo: O(N) para montar, O(1) por consulta
// uso: Muitos C(n, k) com n até uns 10⁷.
#include "../base.h"
#include "modular.cpp"

// >>>
struct Comb {  // C(n, k) mod p em O(1) após O(N) de pré-cálculo
    vector<ll> f, fi;
    Comb(int N) : f(N + 1), fi(N + 1) {
        f[0] = 1;
        for (int i = 1; i <= N; i++) f[i] = f[i - 1] * i % MOD;
        fi[N] = inv(f[N]);
        // inversos de fatoriais de trás p/ frente
        for (int i = N; i > 0; i--) fi[i - 1] = fi[i] * i % MOD;
    }
    ll C(int n, int k) const {
        return (k < 0 || k > n) ? 0 : f[n] * fi[k] % MOD * fi[n - k] % MOD;
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    Comb c(60);
    vector<vector<ll>> p(61, vector<ll>(62, 0));
    for (int n = 0; n <= 60; n++) {
        p[n][0] = 1;
        for (int k = 1; k <= n; k++)
            p[n][k] = (p[n - 1][k - 1] + p[n - 1][k]) % MOD;
        for (int k = -1; k <= n + 1; k++)
            CHECA(c.C(n, k) == (k < 0 ? 0 : p[n][k]));
    }
}
#endif
