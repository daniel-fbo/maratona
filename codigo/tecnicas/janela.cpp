// Janela deslizante
// custo: O(n)
// uso: Maior ou menor trecho contíguo que respeita um limite.
// cuidado: Só vale se encolher a janela nunca piora: com negativos, use prefixo.
#include "../base.h"

// >>>
// duas pontas: maior janela com soma <= S (valores >= 0)
int maior_janela(const vector<int> &v, ll S) {
    int best = 0;
    ll soma = 0;
    for (int l = 0, r = 0; r < (int)v.size(); r++) {
        soma += v[r];                     // estende pela direita
        while (soma > S) soma -= v[l++];  // encolhe pela esquerda
        best = max(best, r - l + 1);
    }
    return best;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 300; t++) {
        auto v = teste::vetor((int)sorteia(0, 25), 0, 9);
        ll S = sorteia(0, 40);
        int b = 0;
        for (int l = 0; l < (int)v.size(); l++) {
            ll s = 0;
            for (int r = l; r < (int)v.size(); r++) {
                s += v[r];
                if (s <= S)
                    b = max(b, r - l + 1);
            }
        }
        CHECA(maior_janela(v, S) == b);
    }
}
#endif
