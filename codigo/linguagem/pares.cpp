// pair, tuple e lambda
// custo: O(1)
// uso: Agrupar valores e ordenar por mais de um critério.
// cuidado: O comparador tem que ser estrito: com <= o sort pode dar RE.
#include "../base.h"

int main() {
    // >>>
    pair<int, string> pr = {3, "tres"};                      // pr.first, pr.second
    tuple<int, int, int> tp = {1, 2, 3};                     // get<0>(tp) ou auto [x, y, z] = tp;
    auto [x, y, z] = tp;
    vector<pair<int, int>> v = {{2, 5}, {1, 9}, {2, 1}};
    sort(v.begin(), v.end());                                // pair ordena por first, depois second
    // lambda: função sem nome, ótima como critério de ordenação
    sort(v.begin(), v.end(), [](const pair<int, int> &a, const pair<int, int> &b) {
        if (a.second != b.second) return a.second > b.second;  // second decrescente
        return a.first < b.first;                            // desempate: first crescente
    });
    int limite = 4;
    auto conta = count_if(v.begin(), v.end(), [&](auto &p) { return p.second > limite; });
    // [&] captura variáveis de fora por referência; [=] por cópia
    // <<<
    CHECA(pr.first == 3 && x + y + z == 6 && v[0].second == 9 && conta == 2);
}
