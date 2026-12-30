// Soma máxima de subvetor (Kadane)
// custo: O(n)
// uso: Melhor trecho contíguo, com negativos.
#include "../base.h"

// >>>
ll kadane(const vector<int> &v) {         // trecho não vazio
    ll fim = v[0], melhor = v[0];         // fim = melhor soma terminando em i
    for (size_t i = 1; i < v.size(); i++) {
        fim = max(fim + v[i], (ll)v[i]);  // continua o trecho ou começa de novo
        melhor = max(melhor, fim);
    }
    return melhor;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 300; t++) {
        auto v = teste::vetor((int)sorteia(1, 15), -9, 9);
        ll b = LLONG_MIN;
        for (size_t l = 0; l < v.size(); l++) {
            ll s = 0;
            for (size_t r = l; r < v.size(); r++)
                b = max(b, s += v[r]);
        }
        CHECA(kadane(v) == b);
    }
}
#endif
