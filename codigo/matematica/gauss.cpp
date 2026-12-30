// Eliminação de Gauss módulo p
// custo: O(n³)
// uso: Sistema linear, posto, valor esperado com ciclos.
#include "../base.h"
#include "modular.cpp"

// >>>
// a = matriz aumentada [A | b]; devolve o posto e uma solução em x (vazia se impossível)
int gauss(vector<vector<ll>> a, vector<ll> &x) {
    int n = a.size(), m = (int)a[0].size() - 1, posto = 0;
    vector<int> onde(m, -1);                // linha do pivô de cada variável
    for (int c = 0; c < m && posto < n; c++) {
        int p = posto;
        while (p < n && a[p][c] == 0) p++;  // com double: maior valor absoluto
        if (p == n) continue;               // variável livre
        swap(a[p], a[posto]);
        ll iv = inv(a[posto][c]);
        for (ll &v : a[posto]) v = v * iv % MOD;
        for (int i = 0; i < n; i++) if (i != posto && a[i][c]) {
            ll f = a[i][c];
            for (int j = c; j <= m; j++)
                a[i][j] = (a[i][j] - f * a[posto][j] % MOD + MOD) % MOD;
        }
        onde[c] = posto++;
    }
    x.assign(m, 0);  // livres ficam 0
    for (int c = 0; c < m; c++) if (onde[c] != -1) x[c] = a[onde[c]][m];
    for (int i = posto; i < n; i++) if (a[i][m]) x.clear();  // 0 = algo: impossível
    return posto;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    int imp = 0;
    for (int t = 0; t < 300; t++) {
        int n = (int)sorteia(1, 4), k = (int)sorteia(1, 4);
        vector<vector<ll>> a(n, vector<ll>(k + 1));
        vector<ll> s(k), x;
        for (ll& v : s)
            v = sorteia(0, 9);
        bool tem = sorteia(0, 1);
        for (auto& l : a) {
            ll r = 0;
            for (int j = 0; j < k; j++)
                l[j] = sorteia(0, 2), r += l[j] * s[j];
            l[k] = tem ? r % MOD : sorteia(0, 5);
        }
        gauss(a, x);
        if (tem)
            CHECA(!x.empty());
        if (x.empty()) {
            imp++;
            continue;
        }
        for (auto& l : a) {
            ll r = 0;
            for (int j = 0; j < k; j++)
                r = (r + l[j] * x[j]) % MOD;
            CHECA(r == l[k]);
        }
    }
    CHECA(imp > 10);
}
#endif
