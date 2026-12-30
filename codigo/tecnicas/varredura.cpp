// Varredura: área da união de retângulos
// custo: O(n² ) simples, O(n log n) com segment tree
// uso: Molde de ordenar eventos e manter o que está ativo.
#include "../base.h"

// >>>
ll area_uniao(const vector<array<ll, 4>> &rs) {  // {x1, y1, x2, y2}
    vector<array<ll, 4>> ev;                     // {x, +1 abre / -1 fecha, y1, y2}
    vector<ll> ys;
    for (auto [x1, y1, x2, y2] : rs) {
        ev.push_back({x1, 1, y1, y2}); ev.push_back({x2, -1, y1, y2});
        ys.push_back(y1); ys.push_back(y2);
    }
    sort(ev.begin(), ev.end());
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());
    vector<int> cobre(ys.size(), 0);  // quantos retângulos cobrem [ys[i], ys[i+1])
    ll area = 0, xant = 0;
    for (auto [x, d, y1, y2] : ev) {
        ll alto = 0;                  // comprimento coberto agora
        for (size_t i = 0; i + 1 < ys.size(); i++) if (cobre[i]) alto += ys[i + 1] - ys[i];
        area += alto * (x - xant);    // faixa entre o evento anterior e este
        xant = x;
        for (size_t i = 0; i + 1 < ys.size(); i++) if (y1 <= ys[i] && ys[i] < y2) cobre[i] += d;
    }
    return area;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 200; t++) {
        int n = (int)sorteia(0, 6);
        vector<array<ll, 4>> r(n);
        set<pair<ll, ll>> s;
        for (auto& [a, b, c, d] : r) {
            a = sorteia(0, 9);
            b = sorteia(0, 9);
            c = sorteia(a + 1, 11);
            d = sorteia(b + 1, 11);
            for (ll x = a; x < c; x++)
                for (ll y = b; y < d; y++)
                    s.insert({x, y});
        }
        CHECA(area_uniao(r) == (ll)s.size());
    }
}
#endif
