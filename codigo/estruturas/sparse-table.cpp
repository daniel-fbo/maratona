// Sparse table
// custo: O(n log n) para montar, O(1) por consulta
// uso: Mínimo, máximo, mdc, AND ou OR em vetor que não muda.
// cuidado: Não serve para soma: os dois blocos se sobrepõem.
#include "../base.h"

// >>>
struct Sparse {
    vector<vector<int>> t;
    Sparse(const vector<int> &v) {
        int n = v.size(), K = __lg(max(n, 1)) + 1;
        t.assign(K, vector<int>(n));
        t[0] = v;  // blocos de tamanho 1
        for (int k = 1; k < K; k++)
            for (int i = 0; i + (1 << k) <= n; i++)
                t[k][i] = min(t[k - 1][i], t[k - 1][i + (1 << (k - 1))]);  // duas metades
    }
    int query(int l, int r) const {                   // min de v[l..r], inclusivo
        int k = __lg(r - l + 1);                      // maior potência que cabe
        return min(t[k][l], t[k][r - (1 << k) + 1]);  // bloco do início e bloco do fim
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int n : {1, 2, 7, 33}) {
        auto v = teste::vetor(n, -99, 99);
        Sparse s(v);
        for (int l = 0; l < n; l++)
            for (int r = l; r < n; r++)
                CHECA(s.query(l, r) == *min_element(v.begin() + l, v.begin() + r + 1));
    }
}
#endif
