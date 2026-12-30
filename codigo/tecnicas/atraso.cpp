// Minimizar o atraso máximo
// custo: O(n log n)
// uso: Tarefas com duração e prazo numa máquina só.
#include "../base.h"

// >>>
ll min_atraso_max(vector<pair<ll, ll>> tarefas) {  // (duração, prazo)
    sort(tarefas.begin(), tarefas.end(), [](auto &a, auto &b) { return a.second < b.second; });
    ll t = 0, pior = 0;
    for (auto [dur, prazo] : tarefas) {
        t += dur;                     // termina em t
        pior = max(pior, t - prazo);  // atraso (negativo = adiantado)
    }
    return pior;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 100; t++) {
        int n = (int)sorteia(1, 6);
        vector<pair<ll, ll>> v(n);
        for (auto& [d, p] : v)
            d = sorteia(1, 6), p = sorteia(1, 15);
        vector<int> o(n);
        iota(o.begin(), o.end(), 0);
        ll b = LLONG_MAX;
        do {
            ll c = 0, w = 0;
            for (int i : o)
                c += v[i].first, w = max(w, c - v[i].second);
            b = min(b, w);
        } while (next_permutation(o.begin(), o.end()));
        CHECA(min_atraso_max(v) == b);
    }
}
#endif
