// Shell sort
// custo: cerca de O(n^1,3)
// uso: Ordenar no lugar, sem recursão e sem memória extra.
#include "../base.h"

// >>>
void shell(vector<int> &v) {
    int n = v.size();
    vector<int> gaps = {1, 4, 10, 23, 57, 132, 301, 701};
    while (gaps.back() < n) gaps.push_back(gaps.back() * 9 / 4);  // estende a sequência
    for (int g = gaps.size() - 1; g >= 0; g--) {
        int h = gaps[g];
        for (int i = h; i < n; i++) {  // insertion sort com passo h
            int x = v[i], j = i;
            while (j >= h && v[j - h] > x) {
                v[j] = v[j - h];
                j -= h;
            }
            v[j] = x;
        }
    }
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 400; t++) {
        auto v = teste::vetor((int)sorteia(0, 60), -20, 20), w = v;
        shell(v);
        sort(w.begin(), w.end());
        CHECA(v == w);
    }
}
#endif
