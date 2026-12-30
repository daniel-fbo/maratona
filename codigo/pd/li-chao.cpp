// Li Chao tree: mínimo de retas
// custo: O(log C) por operação
// uso: dp[i] = min(dp[j] + m[j] * x[i]) com milhares de j.
// cuidado: Para máximo, insira (-m, -b) e negue a resposta.
#include "../base.h"

// >>>
struct LiChao {  // x inteiro em [lo, hi]; mínimo
    struct Reta { ll m, b; ll em(ll x) const { return m * x + b; } };
    struct No { Reta r; int e = -1, d = -1; };
    ll lo, hi;
    vector<No> t;
    LiChao(ll lo, ll hi) : lo(lo), hi(hi) {}
    int insere(int p, ll l, ll r, Reta nova) {
        if (p == -1) { t.push_back({nova, -1, -1}); return (int)t.size() - 1; }
        ll m = l + (r - l) / 2;
        if (nova.em(m) < t[p].r.em(m)) swap(nova, t[p].r);  // a melhor no meio fica aqui
        if (l == r) return p;
        if (nova.em(l) < t[p].r.em(l)) {
            int f = insere(t[p].e, l, m, nova);      // antes de usar t[p]: o vetor pode mudar
            t[p].e = f;
        } else if (nova.em(r) < t[p].r.em(r)) {
            int f = insere(t[p].d, m + 1, r, nova);
            t[p].d = f;
        }
        return p;
    }
    void add(ll m, ll b) { insere(t.empty() ? -1 : 0, lo, hi, {m, b}); }
    ll minimo(ll x) const {
        ll best = LLONG_MAX, l = lo, r = hi;
        for (int p = t.empty() ? -1 : 0; p != -1; ) {
            best = min(best, t[p].r.em(x));
            ll m = l + (r - l) / 2;
            if (x <= m) { p = t[p].e; r = m; } else { p = t[p].d; l = m + 1; }
        }
        return best;
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 60; t++) {
        LiChao c(-50, 50);
        vector<pair<ll, ll>> r;
        for (int i = 0; i < 25; i++) {
            ll m = sorteia(-20, 20), b = sorteia(-300, 300);
            c.add(m, b);
            r.push_back({m, b});
            for (int q = 0; q < 10; q++) {
                ll x = sorteia(-50, 50), k = LLONG_MAX;
                for (auto [u, v] : r)
                    k = min(k, u * x + v);
                CHECA(c.minimo(x) == k);
            }
        }
    }
}
#endif
