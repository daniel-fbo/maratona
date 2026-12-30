// Segment tree genérica: maior soma de subvetor
// custo: O(log n)
// uso: Qualquer resumo que dá para juntar: basta trocar o struct.
#include "../base.h"

// >>>
struct No {                                               // resumo de um intervalo
    ll soma = 0, pre = -4e18, suf = -4e18, best = -4e18;  // valores iniciais = elemento neutro
    No() {}
    No(ll x) : soma(x), pre(x), suf(x), best(x) {}
};

No junta(const No &a, const No &b) {  // a à esquerda de b: a ORDEM importa
    No r;
    r.soma = a.soma + b.soma;
    r.pre = max(a.pre, a.soma + b.pre);
    r.suf = max(b.suf, b.soma + a.suf);
    r.best = max({a.best, b.best, a.suf + b.pre});
    return r;
}

struct Seg {
    int n;
    vector<No> t;
    Seg(const vector<ll> &v) : n(v.size()), t(2 * v.size()) {
        for (int i = 0; i < n; i++) t[n + i] = No(v[i]);
        for (int i = n - 1; i > 0; i--) t[i] = junta(t[2 * i], t[2 * i + 1]);
    }
    void update(int i, ll x) {
        for (t[i += n] = No(x); i >>= 1; ) t[i] = junta(t[2 * i], t[2 * i + 1]);
    }
    No query(int l, int r) const {  // [l, r)
        No a, b;                    // a cresce para a direita, b para a esquerda
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) a = junta(a, t[l++]);
            if (r & 1) b = junta(t[--r], b);
        }
        return junta(a, b);
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int n : {1, 2, 5, 13}) {
        vector<ll> v(n);
        for (ll& x : v)
            x = sorteia(-9, 9);
        Seg s(v);
        for (int t = 0; t < 600; t++) {
            int l = (int)sorteia(0, n - 1), r = (int)sorteia(l, n - 1);
            ll x = sorteia(-9, 9);
            if (t & 1)
                s.update(l, x), v[l] = x;
            else {
                ll b = -4e18;
                for (int i = l; i <= r; i++) {
                    ll z = 0;
                    for (int j = i; j <= r; j++)
                        b = max(b, z += v[j]);
                }
                CHECA(s.query(l, r + 1).best == b);
            }
        }
    }
}
#endif
