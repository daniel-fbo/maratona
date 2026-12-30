// Bucket sort
// custo: O(n) médio, O(n²) no pior caso
// uso: Reais uniformes em [0, 1).
#include "../base.h"

// >>>
void bucket(vector<double> &v) {
    int n = v.size();
    if (n == 0) return;
    vector<vector<double>> b(n);          // n baldes
    for (double x : v) b[min(n - 1, (int)(x * n))].push_back(x);  // balde do x
    int k = 0;
    for (auto &bal : b) {
        sort(bal.begin(), bal.end());     // (insertion sort no livro; dá no mesmo)
        for (double x : bal) v[k++] = x;  // concatena em ordem
    }
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    vector<double> v;
    for (int i = 0; i < 500; i++)
        v.push_back((double)sorteia(0, 999999) / 1e6);
    auto w = v;
    bucket(v);
    sort(w.begin(), w.end());
    CHECA(v == w);
}
#endif
