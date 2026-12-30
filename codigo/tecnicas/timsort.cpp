// Timsort enxuto
// custo: O(n log n), O(n) se já ordenado
// uso: Saber o que Python e Java usam por dentro.
#include "../base.h"
#include "merge.cpp"

// >>>
void insertion(vector<int> &v, int lo, int hi) {  // ordena v[lo..hi]
    for (int i = lo + 1; i <= hi; i++) {
        int x = v[i], j = i - 1;                  // x = carta a inserir
        while (j >= lo && v[j] > x) {             // empurra os maiores para a direita
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = x;  // encaixa x no buraco
    }
}

void timsort(vector<int> &v) {
    const int RUN = 32;
    int n = v.size();
    for (int i = 0; i < n; i += RUN)
        insertion(v, i, min(i + RUN - 1, n - 1));  // 1. ordena cada run
    vector<int> aux(n);
    for (int len = RUN; len < n; len *= 2)         // 2. intercala runs vizinhos
        for (int lo = 0; lo + len < n; lo += 2 * len) {
            int mid = lo + len - 1, hi = min(lo + 2 * len - 1, n - 1);
            if (v[mid] > v[mid + 1])               // já em ordem? pula (dados ordenados: O(n))
                intercala(v, aux, lo, mid, hi);
        }
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 400; t++) {
        auto v = teste::vetor((int)sorteia(0, 60), -20, 20), w = v;
        timsort(v);
        sort(w.begin(), w.end());
        CHECA(v == w);
    }
}
#endif
