// set
// custo: O(log n)
// uso: Conjunto em ordem, com vizinho maior ou menor que x.
// cuidado: lower_bound(s.begin(), s.end(), x) num set é O(n): use s.lower_bound(x).
#include "../base.h"

int main() {
    // >>>
    set<int> s = {5, 1, 9};
    s.insert(3);                                // {1, 3, 5, 9}; insert devolve {iterador, inseriu?}
    bool novo = s.insert(3).second;             // false: já existia
    s.erase(9);                                 // apaga por valor (devolve quantos apagou: 0 ou 1)
    bool tem = s.count(5);                      // 1 ou 0  (C++20: s.contains(5))
    auto it = s.find(4);                        // s.end() se não achar
    int menor = *s.begin(), maior = *s.rbegin();  // extremos em O(1)
    auto lb = s.lower_bound(4);                 // 1º >= 4 -> 5
    auto ub = s.upper_bound(5);                 // 1º > 5 -> end aqui
    // maior <= x: auto p = s.upper_bound(x); if (p != s.begin()) { --p; ... }
    int antes = *prev(s.find(5));               // vizinho anterior: 3
    for (int x : s) cerr << x;                  // percorre em ordem crescente
    for (auto i = s.begin(); i != s.end(); ) {  // apagar enquanto percorre
        if (*i % 2 == 0) i = s.erase(i);        // erase devolve o próximo iterador
        else ++i;
    }

    set<int, greater<int>> desc = {1, 2, 3};  // ordem decrescente
    // <<<
    CHECA(!novo && tem && it == s.end() && menor == 1 && maior == 5 && *lb == 5 && ub == s.end());
    CHECA(antes == 3 && *desc.begin() == 3);
}
