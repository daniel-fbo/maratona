// vector no dia a dia
// custo: O(1) no fim, O(n) no meio
// uso: Criar, preencher, ordenar, inserir e apagar.
#include "../base.h"

int main() {
    // >>>
    vector<int> a;                           // vazio
    vector<int> b(5);                        // 5 zeros
    vector<int> c(5, -1);                    // 5 vezes -1
    vector<int> d = {4, 1, 3};               // lista
    vector<vector<int>> m(3, vector<int>(4, 0));  // matriz 3x4 de zeros
    a.push_back(7);                          // põe no fim, O(1) amortizado
    a.pop_back();                            // tira do fim
    int tam = d.size();                      // tamanho (size_t: cuidado com d.size() - 1 se vazio!)
    sort(d.begin(), d.end());                // crescente: {1, 3, 4}
    sort(d.rbegin(), d.rend());              // decrescente (ou sort(..., greater<int>()))
    reverse(d.begin(), d.end());             // inverte
    int mx = *max_element(d.begin(), d.end());  // maior
    ll s = accumulate(d.begin(), d.end(), 0LL);  // soma (0LL: acumula em ll)
    d.insert(d.begin() + 1, 9);              // insere na posição 1: O(n)
    d.erase(d.begin());                      // remove a posição 0: O(n)
    d.assign(4, 2);                          // vira {2, 2, 2, 2}
    d.clear();                               // esvazia
    // <<<
    CHECA(tam == 3 && mx == 4 && s == 8 && m[2][3] == 0 && b[4] == 0 && c[0] == -1 && d.empty());
}
