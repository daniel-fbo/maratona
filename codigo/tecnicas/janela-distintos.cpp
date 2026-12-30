// Trechos com até k valores distintos
// custo: O(n) médio
// uso: Contar subvetores por quantidade de distintos.
#include "../base.h"

// >>>
ll ate_k(const vector<int> &v, int k) {  // subvetores com no máximo k distintos
    unordered_map<int, int> f;
    ll total = 0;
    for (int l = 0, r = 0; r < (int)v.size(); r++) {
        f[v[r]]++;
        while ((int)f.size() > k)  // distintos demais: encolhe
            if (--f[v[l]] == 0) f.erase(v[l++]); else l++;
        total += r - l + 1;        // todo início em [l, r] serve
    }
    return total;
}

ll exatos_k(const vector<int> &v, int k) { return ate_k(v, k) - ate_k(v, k - 1); }
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 300; t++) {
        auto v = teste::vetor((int)sorteia(0, 20), 1, 5);
        int k = (int)sorteia(1, 5);
        ll b = 0;
        for (size_t l = 0; l < v.size(); l++) {
            set<int> s;
            for (size_t r = l; r < v.size(); r++) {
                s.insert(v[r]);
                b += (int)s.size() == k;
            }
        }
        CHECA(exatos_k(v, k) == b);
    }
}
#endif
