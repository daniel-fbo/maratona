// Troco guloso e teste de canonicidade
// custo: O(n) e O(n * V)
// uso: Moedas como as do real; conferir se o guloso serve.
#include "../base.h"

// >>>
vector<int> troco_guloso(vector<int> moedas, int v) {  // devolve as moedas usadas
    sort(moedas.rbegin(), moedas.rend());              // da maior para a menor
    vector<int> usadas;
    for (int m : moedas)
        while (v >= m) { v -= m; usadas.push_back(m); }
    return v == 0 ? usadas : vector<int>{};  // vazio se não fechou
}

bool canonico(const vector<int> &moedas) {  // compara com a PD até um limite
    int mx = *max_element(moedas.begin(), moedas.end());
    int lim = 2 * mx + 1;              // contraexemplo mínimo (se existir) < soma das 2 maiores
    vector<int> dp(lim + 1, INT_MAX);
    dp[0] = 0;
    for (int v = 1; v <= lim; v++)
        for (int m : moedas)
            if (m <= v && dp[v - m] != INT_MAX) dp[v] = min(dp[v], dp[v - m] + 1);
    for (int v = 1; v <= lim; v++)
        if (dp[v] != INT_MAX && (int)troco_guloso(moedas, v).size() != dp[v]) return false;
    return true;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    CHECA(canonico({1, 5, 10, 25, 50, 100}) && !canonico({1, 3, 4}) &&
          !canonico({1, 15, 25}));
    CHECA(troco_guloso({1, 5, 10}, 27).size() == 5);
}
#endif
