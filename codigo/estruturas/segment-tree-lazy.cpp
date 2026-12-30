// Segment tree com lazy
// custo: O(log n)
// uso: Somar x num intervalo e consultar soma de intervalo.
#include "../base.h"

// >>>
struct SegLazy {
    int n; vector<ll> t, lz;             // t = soma do nó; lz = "a somar nos filhos"
    SegLazy(int n) : n(n), t(4 * n, 0), lz(4 * n, 0) {}
    void aplica(int p, int l, int r, ll x) { t[p] += x * (r - l + 1); lz[p] += x; }
    void empurra(int p, int l, int r) {  // repassa a pendência para os filhos
        if (!lz[p]) return;
        int m = (l + r) / 2;
        aplica(2 * p, l, m, lz[p]);
        aplica(2 * p + 1, m + 1, r, lz[p]);
        lz[p] = 0;
    }
    void update(int a, int b, ll x, int p, int l, int r) {  // v[a..b] += x
        if (b < l || r < a) return;                         // fora
        if (a <= l && r <= b) { aplica(p, l, r, x); return; }  // dentro: marca e para
        empurra(p, l, r);                                   // parcial: desce
        int m = (l + r) / 2;
        update(a, b, x, 2 * p, l, m);
        update(a, b, x, 2 * p + 1, m + 1, r);
        t[p] = t[2 * p] + t[2 * p + 1];
    }
    ll query(int a, int b, int p, int l, int r) {  // soma de v[a..b]
        if (b < l || r < a) return 0;
        if (a <= l && r <= b) return t[p];
        empurra(p, l, r);
        int m = (l + r) / 2;
        return query(a, b, 2 * p, l, m) + query(a, b, 2 * p + 1, m + 1, r);
    }
    void update(int a, int b, ll x) { update(a, b, x, 1, 0, n - 1); }
    ll query(int a, int b) { return query(a, b, 1, 0, n - 1); }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int n : {1, 2, 5, 13}) {
        vector<ll> v(n);
        for (ll& x : v)
            x = sorteia(-9, 9);
        SegLazy s(n);
        for (int i = 0; i < n; i++)
            s.update(i, i, v[i]);
        for (int t = 0; t < 600; t++) {
            int l = (int)sorteia(0, n - 1), r = (int)sorteia(l, n - 1);
            ll x = sorteia(-9, 9);
            if (t & 1) {
                s.update(l, r, x);
                for (int i = l; i <= r; i++)
                    v[i] += x;
            } else
                CHECA(s.query(l, r) == accumulate(v.begin() + l, v.begin() + r + 1, 0LL));
        }
    }
}
#endif
