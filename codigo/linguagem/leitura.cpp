// Leitura e saída
// custo: O(n)
// uso: Ler números, vetor e linha inteira; imprimir com casas decimais.
#include "../base.h"

// >>>
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;                                   // lê um int
    vector<ll> v(n);
    for (auto &x : v) cin >> x;                 // lê n números (auto& = referência ao elemento)
    string nome;
    cin.ignore();                               // descarta o '\n' que sobrou depois do número
    getline(cin, nome);                         // linha inteira, com espaços
    double media = accumulate(v.begin(), v.end(), 0LL) / (double)n;
    cout << "oi, " << nome << '\n';
    cout << fixed << setprecision(2) << media << '\n';  // 2.00
    cout << v.size() << ' ' << v[0] << '\n';
    return 0;
}
// <<<
/* entrada
2
1 3
ana maria
saida
oi, ana maria
2.00
2 1
*/
