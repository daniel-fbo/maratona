// Mochila fracionária
// custo: O(n log n)
// uso: Itens que podem ser cortados.
#include "../base.h"

// >>>
double mochila_fracionaria(vector<pair<ll, ll>> it, ll W) {  // (valor, peso)
    sort(it.begin(), it.end(), [](auto &a, auto &b) {
        return a.first * b.second > b.first * a.second;  // v_a/p_a > v_b/p_b sem double
    });
    double total = 0;
    for (auto [v, p] : it) {
        if (W == 0) break;
        ll pega = min(p, W);  // inteiro ou a fração que cabe
        total += (double)v * pega / p;
        W -= pega;
    }
    return total;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    CHECA(fabs(mochila_fracionaria({{60, 10}, {100, 20}, {120, 30}}, 50) - 240) < 1e-9);
    CHECA(fabs(mochila_fracionaria({{10, 5}}, 100) - 10) < 1e-9);
}
#endif
