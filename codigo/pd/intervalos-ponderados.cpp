// Intervalos com peso
// custo: O(n log n)
// uso: Soma máxima de intervalos que não se sobrepõem.
#include "../base.h"

// >>>
ll weighted_scheduling(vector<array<ll, 3>> iv, vector<int> &escolha) {  // {ini, fim, peso}
    int n = iv.size();
    vector<int> ord(n);
    iota(ord.begin(), ord.end(), 0);
    // pelo fim
    sort(ord.begin(), ord.end(), [&](int a, int b) { return iv[a][1] < iv[b][1]; });
    vector<ll> fins(n);
    for (int j = 0; j < n; j++) fins[j] = iv[ord[j]][1];
    vector<int> p(n);
    for (int j = 0; j < n; j++)  // quantos terminam até o início de j
        // (fim <= ini)
        p[j] = upper_bound(fins.begin(), fins.end(), iv[ord[j]][0]) - fins.begin();
    vector<ll> opt(n + 1, 0);    // opt[j] = melhor usando os j primeiros
    for (int j = 1; j <= n; j++)
        opt[j] = max(opt[j - 1], iv[ord[j - 1]][2] + opt[p[j - 1]]);
    escolha.clear();
    for (int j = n; j > 0; ) {  // reconstrução
        if (iv[ord[j - 1]][2] + opt[p[j - 1]] >= opt[j - 1]) {
            escolha.push_back(ord[j - 1]);
            j = p[j - 1];
        } else j--;
    }
    return opt[n];
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 200; t++) {
        int n = (int)sorteia(1, 8);
        vector<array<ll, 3>> v(n);
        for (auto& [a, b, w] : v)
            a = sorteia(0, 12), b = a + sorteia(1, 6), w = sorteia(1, 9);
        ll b = 0;
        vector<int> e;
        for (int m = 0; m < (1 << n); m++) {
            bool ok = true;
            ll s = 0;
            for (int i = 0; i < n; i++)
                if (m >> i & 1) {
                    s += v[i][2];
                    for (int j = i + 1; j < n; j++)
                        if (m >> j & 1)
                            ok &= v[i][1] <= v[j][0] || v[j][1] <= v[i][0];
                }
            if (ok)
                b = max(b, s);
        }
        ll s = weighted_scheduling(v, e), z = 0;
        for (int i : e)
            z += v[i][2];
        CHECA(s == b && z == b);
    }
}
#endif
