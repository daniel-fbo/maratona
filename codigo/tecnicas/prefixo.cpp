// Soma de prefixo
// custo: O(n) para montar, O(1) por consulta
// uso: Muitas somas de intervalo em vetor que não muda.
#include "../base.h"

// >>>
// soma de v[l..r] em O(1): pre[i] = v[0] + ... + v[i-1]
vector<ll> prefixos(const vector<int> &v) {
    vector<ll> pre(v.size() + 1, 0);
    for (size_t i = 0; i < v.size(); i++) pre[i + 1] = pre[i] + v[i];
    return pre;  // soma(l, r) = pre[r + 1] - pre[l]
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    auto v = teste::vetor(50, -9, 9);
    auto pre = prefixos(v);
    for (int l = 0; l < 50; l++)
        for (int r = l; r < 50; r++)
            CHECA(pre[r + 1] - pre[l] == accumulate(v.begin() + l, v.begin() + r + 1, 0LL));
}
#endif
