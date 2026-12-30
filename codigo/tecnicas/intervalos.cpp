// Máximo de intervalos compatíveis
// custo: O(n log n)
// uso: Uma sala, o maior número de reuniões.
#include "../base.h"

// >>>
// [ini, fim); devolve índices
vector<int> interval_scheduling(const vector<pair<int, int>> &iv) {
    vector<int> idx(iv.size());
    iota(idx.begin(), idx.end(), 0);
    sort(idx.begin(), idx.end(), [&](int a, int b) { return iv[a].second < iv[b].second; });
    vector<int> esc;
    ll fimUlt = LLONG_MIN;
    for (int i : idx)
        if (iv[i].first >= fimUlt) {  // começa depois que o último terminou
            esc.push_back(i);
            fimUlt = iv[i].second;
        }
    return esc;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 200; t++) {
        int n = (int)sorteia(0, 9);
        vector<pair<int, int>> v(n);
        size_t b = 0;
        for (auto& [a, f] : v)
            a = (int)sorteia(0, 12), f = a + (int)sorteia(1, 6);
        for (int m = 0; m < (1 << n); m++) {
            bool ok = true;
            for (int i = 0; i < n; i++)
                for (int j = i + 1; j < n; j++)
                    if ((m >> i & 1) && (m >> j & 1))
                        ok &= v[i].second <= v[j].first || v[j].second <= v[i].first;
            if (ok)
                b = max(b, (size_t)__builtin_popcount(m));
        }
        CHECA(interval_scheduling(v).size() == b);
    }
}
#endif
