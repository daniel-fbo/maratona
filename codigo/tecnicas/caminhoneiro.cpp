// Problema do caminhoneiro
// custo: O(n)
// uso: Mínimo de paradas com tanque L; mínimo de caminhões em ordem fixa.
#include "../base.h"

// >>>
int min_paradas(const vector<ll> &postos, ll D, ll L) {  // -1 se impossível
    ll alcance = L;                                      // até onde chego sem parar
    int paradas = 0;
    size_t i = 0;
    ll melhor = -1;
    while (alcance < D) {
        // último posto alcançável
        while (i < postos.size() && postos[i] <= alcance) melhor = postos[i++];
        if (melhor == -1 || melhor + L <= alcance) return -1;  // não avança mais
        alcance = melhor + L;  // abastece no mais distante possível
        paradas++;
    }
    return paradas;
}

int min_caminhoes(const vector<ll> &w, ll W) {        // pressupõe w[i] <= W
    int caminhoes = 0;
    ll carga = W;                                     // "caminhão atual cheio" força abrir o 1º
    for (ll x : w) {
        if (carga + x > W) { caminhoes++; carga = 0; }  // não cabe: próximo caminhão
        carga += x;
    }
    return caminhoes;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    CHECA(min_paradas({2, 4, 6, 8}, 10, 4) == 2 && min_paradas({1, 9}, 10, 4) == -1 &&
          min_paradas({}, 3, 4) == 0);
    CHECA(min_caminhoes({3, 4, 5, 2}, 7) == 2 && min_caminhoes({}, 7) == 0);
    for (int t = 0; t < 300; t++) {
        set<ll> s;
        int k = (int)sorteia(0, 7);
        while ((int)s.size() < k)
            s.insert(sorteia(1, 19));
        vector<ll> p(s.begin(), s.end());
        ll L = sorteia(1, 12);
        int b = -1;
        for (int m = 0; m < (1 << k); m++) {
            ll at = 0;
            bool ok = true;
            for (int i = 0; i < k; i++)
                if (m >> i & 1) {
                    ok &= p[i] - at <= L;
                    at = p[i];
                }
            ok &= 20 - at <= L;
            int c = __builtin_popcount(m);
            if (ok && (b < 0 || c < b))
                b = c;
        }
        CHECA(min_paradas(p, 20, L) == b);
    }
}
#endif
