// Algoritmo de Mo
// custo: O((n + q) * √n)
// uso: Consultas de intervalo offline em que é fácil pôr e tirar um elemento.
#include "../base.h"

// >>>
// valores 0..n-1
vector<int> distintos(const vector<int> &v, const vector<pair<int, int>> &qs) {
    int n = v.size(), B = max(1, (int)(n / sqrt(max<size_t>(1, qs.size()))));
    vector<int> ord(qs.size()), resp(qs.size()), f(n + 1, 0);
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int a, int b) {
        int x = qs[a].first / B, y = qs[b].first / B;
        if (x != y) return x < y;
        // zigue-zague
        return x & 1 ? qs[a].second > qs[b].second : qs[a].second < qs[b].second;
    });
    int l = 0, r = -1, dist = 0;  // janela atual [l, r]
    auto poe = [&](int i) { dist += f[v[i]]++ == 0; };
    auto tira = [&](int i) { dist -= --f[v[i]] == 0; };
    for (int i : ord) {
        auto [a, b] = qs[i];
        while (l > a) poe(--l);   // primeiro cresce...
        while (r < b) poe(++r);
        while (l < a) tira(l++);  // ...depois encolhe
        while (r > b) tira(r--);
        resp[i] = dist;
    }
    return resp;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 60; t++) {
        int n = (int)sorteia(1, 40);
        auto v = teste::vetor(n, 0, min(n - 1, 8));
        vector<pair<int, int>> q(30);
        for (auto& [a, b] : q)
            a = (int)sorteia(0, n - 1), b = (int)sorteia(a, n - 1);
        auto r = distintos(v, q);
        for (int i = 0; i < 30; i++)
            CHECA(
                r[i] ==
                (int)set<int>(v.begin() + q[i].first, v.begin() + q[i].second + 1).size());
    }
}
#endif
