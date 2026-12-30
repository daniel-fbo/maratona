// Counting sort
// custo: O(n + k)
// uso: Inteiros num intervalo pequeno (k até uns 10⁷).
#include "../base.h"

// >>>
void counting(vector<int> &v) {
    if (v.empty()) return;
    auto [pmn, pmx] = minmax_element(v.begin(), v.end());
    int mn = *pmn, k = *pmx - mn + 1;              // k = tamanho do intervalo
    vector<int> c(k, 0), out(v.size());
    for (int x : v) c[x - mn]++;                   // conta (deslocado pelo mínimo)
    for (int i = 1; i < k; i++) c[i] += c[i - 1];  // c[i] = quantos são <= i
    for (int i = (int)v.size() - 1; i >= 0; i--)   // de trás p/ frente: estável
        out[--c[v[i] - mn]] = v[i];
    v = out;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 400; t++) {
        auto v = teste::vetor((int)sorteia(0, 60), -20, 20), w = v;
        counting(v);
        sort(w.begin(), w.end());
        CHECA(v == w);
    }
}
#endif
