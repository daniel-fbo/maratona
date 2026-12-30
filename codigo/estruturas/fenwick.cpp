// Fenwick (BIT)
// custo: O(log n)
// uso: Soma ou contagem com update de um ponto; k-ésimo.
// cuidado: É 1-indexado: posição 0 trava o laço do add.
#include "../base.h"

// >>>
struct BIT {
    int n; vector<ll> t;
    BIT(int n) : n(n), t(n + 1, 0) {}
    void add(int i, ll x) { for (; i <= n; i += i & -i) t[i] += x; }  // v[i] += x (1-indexado)
    // v[1..i]
    ll sum(int i) const { ll s = 0; for (; i > 0; i -= i & -i) s += t[i]; return s; }
    ll sum(int l, int r) const { return sum(r) - sum(l - 1); }  // v[l..r]
    int kesimo(ll k) const {  // menor i com sum(i) >= k (valores >= 0): O(log n)
        int pos = 0;
        for (int pw = 1 << __lg(n); pw; pw >>= 1)
            // desce em binário
            if (pos + pw <= n && t[pos + pw] < k) { pos += pw; k -= t[pos]; }
        return pos + 1;
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int n : {1, 2, 5, 13}) {
        BIT b(n);
        vector<ll> v(n + 1, 0);
        for (int t = 0; t < 600; t++) {
            int i = (int)sorteia(1, n);
            ll x = sorteia(0, 9);
            b.add(i, x);
            v[i] += x;
            int l = (int)sorteia(1, n), r = (int)sorteia(l, n);
            CHECA(b.sum(l, r) == accumulate(v.begin() + l, v.begin() + r + 1, 0LL));
            ll tot = b.sum(n);
            if (tot) {
                ll k = sorteia(1, tot);
                int p = 1;
                ll s = v[1];
                while (s < k)
                    s += v[++p];
                CHECA(b.kesimo(k) == p);
            }
        }
    }
}
#endif
