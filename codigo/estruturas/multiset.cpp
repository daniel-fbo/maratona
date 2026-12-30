// multiset
// custo: O(log n)
// uso: Repetidos com remoção de um só.
// cuidado: erase(valor) apaga todas as cópias; erase(find(valor)) apaga uma.
#include "../base.h"

int main() {
    // >>>
    multiset<int> ms = {4, 4, 4, 7};
    ms.erase(ms.find(4));          // apaga UMA cópia do 4 -> {4, 4, 7}
    int qtd4 = ms.count(4);        // 2 (count custa O(log n + qtd))
    ms.erase(4);                   // apaga TODAS as cópias de 4 -> {7}
    // multiset como "fila de prioridade com remoção arbitrária": begin() = min, rbegin() = max
    multiset<int> janela = {3, 8, 1};
    janela.erase(janela.find(8));  // tira um valor qualquer que saiu da janela
    // <<<
    CHECA(qtd4 == 2 && ms.size() == 1 && *janela.rbegin() == 3);
}
