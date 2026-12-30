// Heap sort
// custo: O(n log n) sempre
// uso: Pior caso garantido sem memória extra.
#include "../base.h"

// >>>
void desce(vector<int> &v, int n, int i) {  // conserta o heap a partir de i
    while (true) {
        int m = i, l = 2 * i + 1, r = 2 * i + 2;
        if (l < n && v[l] > v[m]) m = l;    // maior entre i e os filhos
        if (r < n && v[r] > v[m]) m = r;
        if (m == i) return;                 // i já é maior que os filhos
        swap(v[i], v[m]);
        i = m;                              // continua descendo
    }
}

void heap_sort(vector<int> &v, int lo, int hi) {        // ordena v[lo..hi] (usado no introsort)
    int n = hi - lo + 1;
    vector<int> w(v.begin() + lo, v.begin() + hi + 1);
    for (int i = n / 2 - 1; i >= 0; i--) desce(w, n, i);  // constrói em O(n)
    for (int fim = n - 1; fim > 0; fim--) {
        swap(w[0], w[fim]);                             // maior vai para o fim
        desce(w, fim, 0);                               // heap encolhe
    }
    copy(w.begin(), w.end(), v.begin() + lo);
}

void heap_sort(vector<int> &v) { if (!v.empty()) heap_sort(v, 0, (int)v.size() - 1); }
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 400; t++) {
        auto v = teste::vetor((int)sorteia(0, 60), -20, 20), w = v;
        heap_sort(v);
        sort(w.begin(), w.end());
        CHECA(v == w);
    }
}
#endif
