// Vetor de diferenças
// custo: O(1) por update, O(n) no fim
// uso: Muitos "some x em [l, r]" e só no fim ler tudo.
#include "../base.h"

// >>>
// muitos "some x em v[l..r]" e só no fim ler tudo: array de diferenças
vector<ll> aplica_updates(int n, const vector<array<int, 3>> &ups) {  // {l, r, x}
    vector<ll> d(n + 1, 0);
    for (auto [l, r, x] : ups) { d[l] += x; d[r + 1] -= x; }  // marca início e fim
    vector<ll> v(n);
    ll run = 0;
    for (int i = 0; i < n; i++) v[i] = run += d[i];  // prefixo das diferenças
    return v;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    vector<array<int, 3>> u;
    vector<ll> b(20, 0);
    for (int i = 0; i < 50; i++) {
        int l = (int)sorteia(0, 19), r = (int)sorteia(l, 19), x = (int)sorteia(-5, 5);
        u.push_back({l, r, x});
        for (int j = l; j <= r; j++)
            b[j] += x;
    }
    CHECA(aplica_updates(20, u) == b);
}
#endif
