// Base de XOR
// custo: O(log V) por operação
// uso: Maior XOR de um subconjunto; quantos XORs distintos.
#include "../base.h"

// >>>
struct BaseXor {
    ll b[60] = {};       // b[i] = vetor com bit mais alto i
    int dim = 0;
    bool insere(ll x) {  // false se já era combinação dos outros
        for (int i = 59; i >= 0; i--) {
            if (!(x >> i & 1)) continue;
            if (!b[i]) { b[i] = x; dim++; return true; }
            x ^= b[i];
        }
        return false;
    }
    ll maximo(ll x = 0) const {  // maior x ^ (subconjunto)
        for (int i = 59; i >= 0; i--) x = max(x, x ^ b[i]);
        return x;
    }
    bool gera(ll x) const {
        for (int i = 59; i >= 0; i--) if (x >> i & 1) x ^= b[i];
        return x == 0;
    }
    // XORs distintos: 2^dim; cada um aparece em 2^(n - dim) subconjuntos
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 200; t++) {
        int n = (int)sorteia(0, 8);
        auto v = teste::vetor(n, 0, 63);
        BaseXor b;
        for (int x : v)
            b.insere(x);
        set<ll> s;
        for (int k = 0; k < (1 << n); k++) {
            ll x = 0;
            for (int i = 0; i < n; i++)
                if (k >> i & 1)
                    x ^= v[i];
            s.insert(x);
        }
        CHECA((1u << b.dim) == s.size() && b.maximo() == *s.rbegin());
        for (ll x = 0; x < 64; x++)
            CHECA(b.gera(x) == (s.count(x) > 0));
    }
}
#endif
