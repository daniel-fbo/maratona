// Template em C++
// custo: O(1)
// uso: Começar qualquer questão. Todo código do site supõe ll e bits/stdc++.h.
// cuidado: Não misture cin e cout com scanf e printf depois do sync_with_stdio(false).
#include "../base.h"


// >>>
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define all(x) (x).begin(), (x).end()
template <class T> bool chmin(T &a, const T &b) { return b < a ? a = b, true : false; }
template <class T> bool chmax(T &a, const T &b) { return a < b ? a = b, true : false; }

void solve() {
    int n;
    cin >> n;
    vector<ll> v(n);
    for (ll &x : v) cin >> x;
    cout << accumulate(all(v), 0LL) << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t;                            // apague se houver um caso só
    while (t--) solve();
}
// <<<
/* entrada
2
3
1 2 3
1
9000000000
saida
6
9000000000
*/
