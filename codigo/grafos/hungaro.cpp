// Atribuição ótima (húngaro)
// custo: O(n² * m)
// uso: n tarefas para n pessoas com custo mínimo, n até uns 500.
#include "../base.h"

// >>>
ll hungaro(const vector<vector<ll>> &a, vector<int> &quem) {  // n linhas <= m colunas
    int n = a.size(), m = a[0].size();
    vector<ll> u(n + 1, 0), v(m + 1, 0);     // potenciais
    vector<int> p(m + 1, 0), way(m + 1, 0);  // p[j] = linha na coluna j (1-indexado)
    for (int i = 1; i <= n; i++) {
        p[0] = i;
        int j0 = 0;
        vector<ll> mn(m + 1, LLONG_MAX);
        vector<bool> usado(m + 1, false);
        do {
            usado[j0] = true;
            int i0 = p[j0], j1 = 0;
            ll d = LLONG_MAX;
            for (int j = 1; j <= m; j++) if (!usado[j]) {
                ll cur = a[i0 - 1][j - 1] - u[i0] - v[j];
                if (cur < mn[j]) { mn[j] = cur; way[j] = j0; }
                if (mn[j] < d) { d = mn[j]; j1 = j; }
            }
            for (int j = 0; j <= m; j++)
                if (usado[j]) {
                    u[p[j]] += d;
                    v[j] -= d;
                } else if (mn[j] != LLONG_MAX)
                    mn[j] -= d;
            j0 = j1;
        } while (p[j0] != 0);
        for (; j0; j0 = way[j0]) p[j0] = p[way[j0]];
    }
    quem.assign(n, -1);  // quem[i] = coluna da linha i
    for (int j = 1; j <= m; j++) if (p[j]) quem[p[j] - 1] = j - 1;
    return -v[0];
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 300; t++) {
        int n = (int)sorteia(1, 5), m = (int)sorteia(n, 6);
        vector<vector<ll>> a(n, vector<ll>(m));
        for (auto& l : a)
            for (ll& x : l)
                x = sorteia(-9, 9);
        function<ll(int, int)> f = [&](int i, int us) {
            if (i == n)
                return 0LL;
            ll b = 1e9;
            for (int j = 0; j < m; j++)
                if (!(us >> j & 1))
                    b = min(b, a[i][j] + f(i + 1, us | 1 << j));
            return b;
        };
        vector<int> q;
        ll r = hungaro(a, q), s = 0;
        for (int i = 0; i < n; i++)
            s += a[i][q[i]];
        CHECA(r == f(0, 0) && s == r);
    }
}
#endif
