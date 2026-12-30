// Quick sort com pivô aleatório
// custo: O(n log n) médio, O(n²) no pior caso
// uso: Entender a partição de Hoare e a de três vias.
// cuidado: Em Hoare a recursão é (lo, j) e (j + 1, hi), não j - 1.
#include "../base.h"

// >>>
// semente pelo relógio
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
void quick(vector<int> &v, int lo, int hi) {
    if (lo >= hi) return;
    int p = v[lo + rng() % (hi - lo + 1)];  // valor do pivô sorteado
    int i = lo - 1, j = hi + 1;
    while (true) {                          // Hoare: dois índices vindo das pontas
        do i++; while (v[i] < p);           // para num >= p
        do j--; while (v[j] > p);           // para num <= p
        if (i >= j) break;                  // cruzaram: v[lo..j] <= p <= v[j+1..hi]
        swap(v[i], v[j]);
    }
    quick(v, lo, j);  // atenção: j, não j - 1 (Hoare)
    quick(v, j + 1, hi);
}

void quick_sort(vector<int> &v) { if (!v.empty()) quick(v, 0, (int)v.size() - 1); }
void quick3(vector<int> &v, int lo, int hi) {
    if (lo >= hi) return;
    int p = v[lo + rng() % (hi - lo + 1)];
    // menores em [lo, lt), iguais em [lt, i), maiores em (gt, hi]
    int lt = lo, i = lo, gt = hi;
    while (i <= gt) {
        if (v[i] < p) swap(v[lt++], v[i++]);  // menor: vai para a esquerda
        else if (v[i] > p) swap(v[i], v[gt--]);  // maior: vai para o fim (não avança i!)
        else i++;                           // igual: fica no meio
    }
    quick3(v, lo, lt - 1);  // só os menores
    quick3(v, gt + 1, hi);  // só os maiores
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 400; t++) {
        auto v = teste::vetor((int)sorteia(0, 60), -20, 20), w = v;
        if (t & 1)
            quick_sort(v);
        else
            quick3(v, 0, (int)v.size() - 1);
        sort(w.begin(), w.end());
        CHECA(v == w);
    }
}
#endif
