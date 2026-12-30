// Merge sort
// custo: O(n log n)
// uso: Ordenação estável; base da contagem de inversões.
#include "../base.h"

// >>>
void intercala(vector<int> &v, vector<int> &aux, int lo, int mid, int hi) {
    int i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi)
        aux[k++] = (v[j] < v[i]) ? v[j++] : v[i++];  // empate: esquerda primeiro (estável)
    while (i <= mid) aux[k++] = v[i++];              // sobras da esquerda
    while (j <= hi)  aux[k++] = v[j++];              // sobras da direita
    for (k = lo; k <= hi; k++) v[k] = aux[k];        // copia de volta
}

void merge_rec(vector<int> &v, vector<int> &aux, int lo, int hi) {
    if (lo >= hi) return;              // 0 ou 1 elemento: ordenado
    int mid = lo + (hi - lo) / 2;
    merge_rec(v, aux, lo, mid);        // ordena a esquerda
    merge_rec(v, aux, mid + 1, hi);    // ordena a direita
    if (v[mid] <= v[mid + 1]) return;  // já em ordem: pula (ótimo p/ quase ordenado)
    intercala(v, aux, lo, mid, hi);
}

void merge_sort(vector<int> &v) {
    vector<int> aux(v.size());  // aloca UMA vez (não a cada chamada)
    if (!v.empty()) merge_rec(v, aux, 0, (int)v.size() - 1);
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 400; t++) {
        auto v = teste::vetor((int)sorteia(0, 60), -20, 20), w = v;
        merge_sort(v);
        sort(w.begin(), w.end());
        CHECA(v == w);
    }
}
#endif
