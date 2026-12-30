// Subconjuntos e permutações
// custo: O(2^n) e O(n!)
// uso: Testar todas as escolhas com n pequeno.
#include "../base.h"

// >>>
vector<int> atual;
vector<vector<int>> todos;
void subconjuntos(const vector<int> &v, int i) {
    if (i == (int)v.size()) { todos.push_back(atual); return; }  // decidiu todos
    subconjuntos(v, i + 1);  // escolha 1: NÃO pega v[i]
    atual.push_back(v[i]);   // escolha 2: pega v[i]
    subconjuntos(v, i + 1);
    atual.pop_back();        // desfaz (volta ao estado anterior)
}

vector<bool> usado;
void permuta(const vector<int> &v) {
    if (atual.size() == v.size()) { todos.push_back(atual); return; }
    for (int i = 0; i < (int)v.size(); i++) {
        if (usado[i]) continue;
        usado[i] = true; atual.push_back(v[i]);  // escolhe
        permuta(v);                              // explora
        usado[i] = false; atual.pop_back();      // desfaz
    }
}

// sem recursão, com v ordenado antes:
//     do { ... } while (next_permutation(v.begin(), v.end()));
// subconjuntos com bits: for (int m = 0; m < (1 << n); m++) -> v[i] entra se (m >> i) & 1
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    subconjuntos({1, 2, 3, 4}, 0);
    CHECA(todos.size() == 16 && atual.empty());
    todos.clear();
    usado.assign(4, false);
    permuta({1, 2, 3, 4});
    CHECA(todos.size() == 24 && set<vector<int>>(todos.begin(), todos.end()).size() == 24);
}
#endif
