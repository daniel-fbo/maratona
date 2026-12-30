// Fenwick com update de intervalo
// custo: O(log n)
// uso: Somar x em [l, r] e consultar soma de [l, r], com pouco código.
#include "../base.h"
#include "fenwick.cpp"

// >>>
// só para ler um ponto, um Fenwick da diferença basta:
// v[l..r] += x é add(l, x) e add(r + 1, -x); v[i] é sum(i)
struct BITRange {                   // intervalo/intervalo com dois BITs
    BIT b1, b2;
    BITRange(int n) : b1(n + 1), b2(n + 1) {}
    void add(int l, int r, ll x) {  // v[l..r] += x
        b1.add(l, x); b1.add(r + 1, -x);
        b2.add(l, x * (l - 1)); b2.add(r + 1, -x * r);
    }
    ll pref(int i) const { return b1.sum(i) * i - b2.sum(i); }  // v[1..i]
    ll sum(int l, int r) const { return pref(r) - pref(l - 1); }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    int n = 13;
    BITRange b(n);
    vector<ll> v(n + 1, 0);
    for (int t = 0; t < 1000; t++) {
        int l = (int)sorteia(1, n), r = (int)sorteia(l, n);
        ll x = sorteia(-9, 9);
        b.add(l, r, x);
        for (int i = l; i <= r; i++)
            v[i] += x;
        l = (int)sorteia(1, n);
        r = (int)sorteia(l, n);
        CHECA(b.sum(l, r) == accumulate(v.begin() + l, v.begin() + r + 1, 0LL));
    }
}
#endif
