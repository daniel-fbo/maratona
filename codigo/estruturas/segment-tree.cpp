// Segment tree iterativa
// custo: O(log n)
// uso: Consulta de intervalo com update de um ponto.
// cuidado: query(l, r) aqui é com r exclusivo.
#include "../base.h"

// >>>
// soma; para outra operação, troque '+' e o neutro 0
struct SegIter {
    int n; vector<ll> t;
    SegIter(const vector<ll> &v) : n(v.size()), t(2 * v.size()) {
        for (int i = 0; i < n; i++) t[n + i] = v[i];  // folhas em t[n..2n-1]
        for (int i = n - 1; i > 0; i--) t[i] = t[2 * i] + t[2 * i + 1];  // pais
    }
    void update(int i, ll x) {  // v[i] = x
        // sobe combinando com o irmão
        for (t[i += n] = x; i > 1; i >>= 1) t[i >> 1] = t[i] + t[i ^ 1];
    }
    ll query(int l, int r) {           // soma de v[l..r) (r EXCLUSIVO)
        ll res = 0;
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) res += t[l++];  // l é filho direito: entra sozinho
            if (r & 1) res += t[--r];  // r-1 é filho esquerdo: entra sozinho
        }
        return res;
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int n : {1, 2, 5, 13}) {
        vector<ll> v(n);
        for (ll& x : v)
            x = sorteia(-9, 9);
        SegIter s(v);
        for (int t = 0; t < 600; t++) {
            int l = (int)sorteia(0, n - 1), r = (int)sorteia(l, n - 1);
            ll x = sorteia(-9, 9);
            if (t & 1)
                s.update(l, x), v[l] = x;
            else
                CHECA(s.query(l, r + 1) ==
                      accumulate(v.begin() + l, v.begin() + r + 1, 0LL));
        }
    }
}
#endif
