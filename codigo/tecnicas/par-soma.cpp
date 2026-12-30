// Dois ponteiros em vetor ordenado
// custo: O(n)
// uso: Existe par com soma alvo? Também par mais próximo do alvo.
#include "../base.h"

// >>>
// duas pontas em vetor ordenado: existe par com soma alvo?
bool par_soma(const vector<int> &ord, ll alvo) {
    int i = 0, j = (int)ord.size() - 1;
    while (i < j) {
        ll s = (ll)ord[i] + ord[j];
        if (s == alvo) return true;
        if (s < alvo) i++; else j--;  // pequeno demais: aumenta o menor
    }
    return false;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 300; t++) {
        auto v = teste::vetor((int)sorteia(0, 12), -9, 9);
        sort(v.begin(), v.end());
        ll a = sorteia(-20, 20);
        bool b = false;
        for (size_t i = 0; i < v.size(); i++)
            for (size_t j = i + 1; j < v.size(); j++)
                b |= v[i] + v[j] == a;
        CHECA(par_soma(v, a) == b);
    }
}
#endif
