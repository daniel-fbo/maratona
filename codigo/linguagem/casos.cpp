// Vários casos e fim da entrada
// custo: O(n)
// uso: Entrada com T casos, ou sem dizer quantos.
#include "../base.h"

// >>>
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;  // número de casos
    for (int tc = 1; tc <= T; tc++) {
        ll n; cin >> n;
        cout << "Case #" << tc << ": " << n * (n + 1) / 2 << '\n';
    }
    // até o fim da entrada (quando não dizem quantos):
    // int x; while (cin >> x) { ... }          // cin >> x vira false no EOF
    // string linha; while (getline(cin, linha)) { ... }
    return 0;
}
// <<<
/* entrada
2
3
1000000000
saida
Case #1: 6
Case #2: 500000000500000000
*/
