// Mínimo de salas
// custo: O(n log n)
// uso: Agendar todos os intervalos; máximo de simultâneos.
#include "../base.h"

// >>>
int interval_partitioning(vector<pair<int, int>> iv, vector<int> &sala) {  // [ini, fim)
    int n = iv.size();
    vector<int> idx(n);
    iota(idx.begin(), idx.end(), 0);
    sort(idx.begin(), idx.end(), [&](int a, int b) { return iv[a].first < iv[b].first; });
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> livres;  // (fim, sala)
    sala.assign(n, -1);
    int nsalas = 0;
    for (int i : idx) {
        if (!livres.empty() && livres.top().first <= iv[i].first) {  // alguma sala já liberou
            sala[i] = livres.top().second;
            livres.pop();
        } else sala[i] = nsalas++;  // abre sala nova
        livres.push({iv[i].second, sala[i]});
    }
    return nsalas;
}

int profundidade(const vector<pair<int, int>> &iv) {  // só o número: eventos +1/-1
    vector<pair<int, int>> ev;
    for (auto [a, b] : iv) { ev.push_back({a, +1}); ev.push_back({b, -1}); }
    sort(ev.begin(), ev.end());                // em empate, -1 vem antes (fecha antes de abrir)
    int cur = 0, best = 0;
    for (auto [t, d] : ev) best = max(best, cur += d);
    return best;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 200; t++) {
        int n = (int)sorteia(0, 12);
        vector<pair<int, int>> v(n);
        vector<int> s;
        for (auto& [a, f] : v)
            a = (int)sorteia(0, 12), f = a + (int)sorteia(1, 6);
        CHECA(interval_partitioning(v, s) == profundidade(v));
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                if (s[i] == s[j])
                    CHECA(v[i].second <= v[j].first || v[j].second <= v[i].first);
    }
}
#endif
