// Ordenar com a STL
// custo: O(n log n)
// uso: Vários critérios, ordenar índices e k-ésimo.
#include "../base.h"

int main() {
    // >>>
    vector<string> nomes = {"bia", "ana", "carlos", "li"};
    sort(nomes.begin(), nomes.end(), [](const string &a, const string &b) {
        if (a.size() != b.size()) return a.size() < b.size();  // 1º critério: tamanho
        return a < b;                                          // 2º: alfabético
    });                                                        // {li, ana, bia, carlos}
    vector<int> nota = {70, 90, 70, 85};
    vector<int> idx(nota.size());
    iota(idx.begin(), idx.end(), 0);                           // idx = {0, 1, 2, 3}
    stable_sort(idx.begin(), idx.end(), [&](int i, int j) { return nota[i] > nota[j]; });
    // idx = {1, 3, 0, 2}: ranking sem mexer em 'nota'; empates mantêm a ordem original
    vector<int> w = {9, 4, 7, 1, 8};
    nth_element(w.begin(), w.begin() + 2, w.end());  // w[2] = 7 (3º menor)
    // <<<
    CHECA(nomes[0] == "li" && nomes[3] == "carlos" && idx == vector<int>({1, 3, 0, 2}) && w[2] == 7);
}
