// Meet in the middle
// custo: O(2^(n/2) * n)
// uso: Subconjuntos com n até uns 40.
#include "../base.h"

// >>>
vector<ll> somas(const vector<ll> &v, int de, int ate) {  // somas dos subconjuntos
    vector<ll> s = {0};
    for (int i = de; i < ate; i++) {
        int t = s.size();
        for (int j = 0; j < t; j++) s.push_back(s[j] + v[i]);
    }
    return s;
}

ll conta_soma(const vector<ll> &v, ll alvo) {  // quantos subconjuntos somam alvo
    int n = v.size();
    vector<ll> a = somas(v, 0, n / 2), b = somas(v, n / 2, n);
    sort(b.begin(), b.end());
    ll total = 0;
    for (ll x : a) {
        auto [l, r] = equal_range(b.begin(), b.end(), alvo - x);
        total += r - l;
    }
    return total;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 100; t++) {
        int n = (int)sorteia(0, 12);
        vector<ll> v(n);
        for (ll& x : v)
            x = sorteia(-6, 6);
        ll a = sorteia(-10, 10), b = 0;
        for (int m = 0; m < (1 << n); m++) {
            ll s = 0;
            for (int i = 0; i < n; i++)
                if (m >> i & 1)
                    s += v[i];
            b += s == a;
        }
        CHECA(conta_soma(v, a) == b);
    }
}
#endif
