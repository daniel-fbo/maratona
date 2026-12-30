// Contagem de inversões
// custo: O(n log n)
// uso: Mínimo de trocas entre vizinhos; quão fora de ordem está.
// cuidado: A resposta chega a n²/2: use long long.
#include "../base.h"

// >>>
ll conta_inv(vector<int> &v, vector<int> &aux, int lo, int hi) {
    if (lo >= hi) return 0;
    int mid = lo + (hi - lo) / 2;
    ll inv = conta_inv(v, aux, lo, mid) + conta_inv(v, aux, mid + 1, hi);
    int i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi) {
        if (v[i] <= v[j]) aux[k++] = v[i++];  // <=: iguais NÃO são inversão
        else {
            aux[k++] = v[j++];
            inv += mid - i + 1;               // v[j] é menor que v[i..mid] inteiro
        }
    }
    while (i <= mid) aux[k++] = v[i++];
    while (j <= hi) aux[k++] = v[j++];
    copy(aux.begin() + lo, aux.begin() + hi + 1, v.begin() + lo);
    return inv;
}

ll inversoes(vector<int> v) {  // cópia: não destrói o original
    vector<int> aux(v.size());
    return v.empty() ? 0 : conta_inv(v, aux, 0, (int)v.size() - 1);
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 300; t++) {
        auto v = teste::vetor((int)sorteia(0, 40), 0, 15);
        ll b = 0;
        for (size_t i = 0; i < v.size(); i++)
            for (size_t j = i + 1; j < v.size(); j++)
                b += v[i] > v[j];
        CHECA(inversoes(v) == b);
    }
}
#endif
