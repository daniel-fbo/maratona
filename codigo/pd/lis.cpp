// Maior subsequência crescente
// custo: O(n log n)
// uso: Maior cadeia em ordem; empilhar caixas.
// cuidado: lower_bound dá estritamente crescente; upper_bound, não decrescente.
#include "../base.h"

// >>>
int lis_quadratica(const vector<int> &v) {
    int n = v.size(), best = 0;
    vector<int> dp(n, 1);  // base: cada elemento sozinho
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++)
            if (v[j] < v[i]) dp[i] = max(dp[i], dp[j] + 1);  // estende a melhor que cabe antes
        best = max(best, dp[i]);
    }
    return best;
}

vector<int> lis(const vector<int> &v) {        // devolve UMA LIS (estritamente crescente)
    int n = v.size();
    vector<int> cauda, idx, pai(n, -1);        // idx[k] = índice que está em cauda[k]
    for (int i = 0; i < n; i++) {
        // upper_bound: não-decrescente
        int k = lower_bound(cauda.begin(), cauda.end(), v[i]) - cauda.begin();
        if (k == (int)cauda.size()) { cauda.push_back(v[i]); idx.push_back(i); }
        else { cauda[k] = v[i]; idx[k] = i; }  // final menor para o tamanho k+1
        if (k > 0) pai[i] = idx[k - 1];        // anterior na subsequência
    }
    vector<int> r;
    for (int i = idx.empty() ? -1 : idx.back(); i != -1; i = pai[i]) r.push_back(v[i]);
    reverse(r.begin(), r.end());
    return r;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 300; t++) {
        auto v = teste::vetor((int)sorteia(1, 14), 0, 9);
        auto r = lis(v);
        CHECA((int)r.size() == lis_quadratica(v));
        for (size_t i = 1; i < r.size(); i++)
            CHECA(r[i - 1] < r[i]);
        size_t k = 0;
        for (int x : v)
            if (k < r.size() && x == r[k])
                k++;
        CHECA(k == r.size());
    }
}
#endif
