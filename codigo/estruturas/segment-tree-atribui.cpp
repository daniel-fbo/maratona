// Segment tree: atribuir e somar em intervalo, mínimo
// custo: O(log n)
// uso: "Troque todos de [l, r] por x" junto com soma e mínimo.
#include "../base.h"

// >>>
struct SegAtrib {
    static constexpr ll NADA = LLONG_MIN;  // sem atribuição pendente
    int n;
    vector<ll> mn, som, atr;               // atr age antes de som
    SegAtrib(int n) : n(n), mn(4 * n, 0), som(4 * n, 0), atr(4 * n, NADA) {}
    void poe(int p, ll x) { mn[p] = x; atr[p] = x; som[p] = 0; }
    void soma(int p, ll x) { mn[p] += x; som[p] += x; }
    void empurra(int p) {
        for (int f : {2 * p, 2 * p + 1}) {
            if (atr[p] != NADA) poe(f, atr[p]);
            if (som[p]) soma(f, som[p]);
        }
        atr[p] = NADA; som[p] = 0;
    }
    void update(int a, int b, ll x, bool atribui, int p, int l, int r) {
        if (b < l || r < a) return;
        if (a <= l && r <= b) { if (atribui) poe(p, x); else soma(p, x); return; }
        empurra(p);
        int m = (l + r) / 2;
        update(a, b, x, atribui, 2 * p, l, m);
        update(a, b, x, atribui, 2 * p + 1, m + 1, r);
        mn[p] = min(mn[2 * p], mn[2 * p + 1]);
    }
    ll query(int a, int b, int p, int l, int r) {
        if (b < l || r < a) return LLONG_MAX;
        if (a <= l && r <= b) return mn[p];
        empurra(p);
        int m = (l + r) / 2;
        return min(query(a, b, 2 * p, l, m), query(a, b, 2 * p + 1, m + 1, r));
    }
    void atribui(int a, int b, ll x) { update(a, b, x, true, 1, 0, n - 1); }
    void soma_em(int a, int b, ll x) { update(a, b, x, false, 1, 0, n - 1); }
    ll minimo(int a, int b) { return query(a, b, 1, 0, n - 1); }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int n : {1, 2, 5, 13}) {
        vector<ll> v(n);
        for (ll& x : v)
            x = sorteia(-9, 9);
        SegAtrib s(n);
        for (int i = 0; i < n; i++)
            s.atribui(i, i, v[i]);
        for (int t = 0; t < 600; t++) {
            int l = (int)sorteia(0, n - 1), r = (int)sorteia(l, n - 1);
            ll x = sorteia(-9, 9);
            if (t % 3 == 0) {
                s.atribui(l, r, x);
                for (int i = l; i <= r; i++)
                    v[i] = x;
            } else if (t % 3 == 1) {
                s.soma_em(l, r, x);
                for (int i = l; i <= r; i++)
                    v[i] += x;
            } else
                CHECA(s.minimo(l, r) == *min_element(v.begin() + l, v.begin() + r + 1));
        }
    }
}
#endif
