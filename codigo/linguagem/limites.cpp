// lower_bound, unique e compressão
// custo: O(n log n)
// uso: Contar ocorrências, tirar repetidos e trocar valores até 10⁹ por índices 0..k-1.
#include "../base.h"

int main() {
    // >>>
    vector<int> v = {5, 1, 4, 1, 5, 9, 2};
    sort(v.begin(), v.end());                                 // {1, 1, 2, 4, 5, 5, 9}
    int pos = lower_bound(v.begin(), v.end(), 4) - v.begin();  // índice do 1º >= 4 -> 3
    int qtd5 = upper_bound(v.begin(), v.end(), 5) - lower_bound(v.begin(), v.end(), 5);  // 2
    vector<int> u = v;
    u.erase(unique(u.begin(), u.end()), u.end());             // sem repetidos: {1, 2, 4, 5, 9}
    // compressão: troca cada valor pelo seu índice entre os distintos (valores até 1e9 -> 0..k-1)
    vector<int> orig = {100, 7, 100, 3000};
    vector<int> s = orig;                                     // distintos ordenados: {7, 100, 3000}
    sort(s.begin(), s.end());
    s.erase(unique(s.begin(), s.end()), s.end());
    vector<int> comp(orig.size());
    for (size_t i = 0; i < orig.size(); i++)
        comp[i] = lower_bound(s.begin(), s.end(), orig[i]) - s.begin();  // {1, 0, 1, 2}
    // <<<
    CHECA(pos == 3 && qtd5 == 2 && u.size() == 5 && comp == vector<int>({1, 0, 1, 2}));
}
