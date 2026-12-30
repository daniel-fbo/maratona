// priority_queue na prática
// custo: O(log n)
// uso: Lembrar a sintaxe de mínimo, pares e critério próprio.
// cuidado: Não tem remoção do meio: empilhe de novo e ignore as entradas velhas.
#include "../base.h"

int main() {
    // >>>
    priority_queue<int> pqmax;                             // padrão: MÁXIMO no topo
    priority_queue<int, vector<int>, greater<int>> pqmin;  // mínimo no topo
    for (int x : {5, 1, 8, 3}) { pqmax.push(x); pqmin.push(x); }
    // pares: ordena por first, depois second -> ótimo para (distância, vértice) no Dijkstra
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
    pq.push({7, 2}); pq.push({3, 5});
    auto [d, u] = pq.top(); pq.pop();  // d = 3, u = 5
    // critério próprio: o comparador diz quem tem MENOS prioridade (fica embaixo)
    auto cmp = [](const pair<int, string> &a, const pair<int, string> &b) {
        return a.first > b.first;      // ">" => menor first sai primeiro
    };

    priority_queue<pair<int, string>, vector<pair<int, string>>, decltype(cmp)> tarefas(cmp);
    tarefas.push({2, "lavar"}); tarefas.push({1, "estudar"});
    // truque: para max-heap de pares com 'menor primeiro', empilhe {-chave, valor}
    // <<<
    CHECA(pqmax.top() == 8 && pqmin.top() == 1 && d == 3 && u == 5 && tarefas.top().second == "estudar");
}
