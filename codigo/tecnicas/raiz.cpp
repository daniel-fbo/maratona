// Decomposição em blocos (raiz)
// custo: O(√n) por operação
// uso: Operação de intervalo que não cabe numa segment tree.
#include "../base.h"

// >>>
struct Blocos {              // some x em [l, r]; quantos valores < c em [l, r]
    int n, B;
    vector<ll> v, lz;        // lz[b] = soma pendente do bloco b
    vector<vector<ll>> ord;  // valores de cada bloco, ordenados
    Blocos(const vector<ll> &a)
            : n(a.size()), B(max(1, (int)sqrt(n))), v(a), lz(n / B + 1), ord(n / B + 1) {
        for (int b = 0; b <= (n - 1) / B; b++) refaz(b);
    }
    void refaz(int b) {
        ord[b].assign(v.begin() + b * B, v.begin() + min(n, (b + 1) * B));
        sort(ord[b].begin(), ord[b].end());
    }
    void soma(int l, int r, ll x) {
        int bl = l / B, br = r / B;
        if (bl == br) { for (int i = l; i <= r; i++) v[i] += x; refaz(bl); return; }
        for (int i = l; i < (bl + 1) * B; i++) v[i] += x;  // ponta esquerda
        for (int i = br * B; i <= r; i++) v[i] += x;       // ponta direita
        refaz(bl); refaz(br);
        for (int b = bl + 1; b < br; b++) lz[b] += x;      // blocos inteiros: O(1) cada
    }
    int menores(int l, int r, ll c) const {
        int bl = l / B, br = r / B, q = 0;
        if (bl == br) { for (int i = l; i <= r; i++) q += v[i] + lz[bl] < c; return q; }
        for (int i = l; i < (bl + 1) * B; i++) q += v[i] + lz[bl] < c;
        for (int i = br * B; i <= r; i++) q += v[i] + lz[br] < c;
        for (int b = bl + 1; b < br; b++)
            q += lower_bound(ord[b].begin(), ord[b].end(), c - lz[b]) - ord[b].begin();
        return q;
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int n : {1, 2, 9, 30}) {
        vector<ll> a(n);
        for (ll& x : a)
            x = sorteia(-9, 9);
        Blocos b(a);
        for (int t = 0; t < 400; t++) {
            int l = (int)sorteia(0, n - 1), r = (int)sorteia(l, n - 1);
            ll x = sorteia(-5, 5);
            if (t & 1) {
                b.soma(l, r, x);
                for (int i = l; i <= r; i++)
                    a[i] += x;
            } else {
                int q = 0;
                for (int i = l; i <= r; i++)
                    q += a[i] < x;
                CHECA(b.menores(l, r, x) == q);
            }
        }
    }
}
#endif
