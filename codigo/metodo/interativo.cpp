// Problema interativo
// custo: O(log n) perguntas
// uso: O programa conversa com o juiz: pergunta, lê a resposta, pergunta de novo.
// cuidado: Sem descarregar a saída a cada pergunta, o juiz espera para sempre.
#include "../base.h"

// >>>
// adivinhar x em [1, n] perguntando "? m"; a resposta é 1 se x >= m, 0 se não
bool pergunta(ll m) {
    cout << "? " << m << endl;           // aqui o endl é OBRIGATÓRIO: ele descarrega
    int r;
    cin >> r;
    if (r == -1) exit(0);                // muitos juízes mandam -1 quando você erra
    return r;
}
int main() {
    ll n;
    cin >> n;
    ll lo = 1, hi = n;
    while (lo < hi) {
        ll m = lo + (hi - lo + 1) / 2;
        if (pergunta(m)) lo = m; else hi = m - 1;
    }
    cout << "! " << lo << endl;
}
// <<<
/* entrada
10
1 0 1
saida
? 6
? 8
? 7
! 7
*/
