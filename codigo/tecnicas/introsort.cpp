// Introsort
// custo: O(n log n) garantido
// uso: Saber o que o std::sort faz por dentro.
#include "../base.h"
#include "heap-sort.cpp"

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

void intro_rec(vector<int> &v, int lo, int hi, int prof) {
    while (hi - lo > 16) {                            // trechos pequenos ficam para o insertion
        if (prof-- == 0) { heap_sort(v, lo, hi); return; }  // fundo demais: heap sort
        int m = lo + (hi - lo) / 2;                   // mediana de três como pivô
        if (v[m] < v[lo]) swap(v[m], v[lo]);
        if (v[hi] < v[lo]) swap(v[hi], v[lo]);
        if (v[hi] < v[m]) swap(v[hi], v[m]);
        int p = v[m], i = lo - 1, j = hi + 1;
        while (true) {  // Hoare
            do i++; while (v[i] < p);
            do j--; while (v[j] > p);
            if (i >= j) break;
            swap(v[i], v[j]);
        }
        intro_rec(v, lo, j, prof);  // recursão no lado esquerdo...
        lo = j + 1;                 // ...e laço no direito (menos pilha)
    }
}

void introsort(vector<int> &v) {
    if (v.size() < 2) return;
    intro_rec(v, 0, (int)v.size() - 1, 2 * __lg(v.size()));  // __lg = floor(log2)
    insertion(v, 0, (int)v.size() - 1);  // passada final: quase ordenado -> O(n)
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 400; t++) {
        auto v = teste::vetor((int)sorteia(0, 60), -20, 20), w = v;
        introsort(v);
        sort(w.begin(), w.end());
        CHECA(v == w);
    }
}
#endif
