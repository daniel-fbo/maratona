// Padrões que se resolvem com mapa
// custo: O(n) médio
// uso: Frequência, par com soma alvo, subvetor com soma k, anagramas.
#include "../base.h"

// >>>
map<int, int> frequencia(const vector<int> &v) {
    map<int, int> f;
    for (int x : v) f[x]++;  // aqui o [] criar com 0 é útil
    return f;
}

// índices i < j com v[i] + v[j] = alvo
pair<int, int> two_sum(const vector<int> &v, int alvo) {
    unordered_map<int, int> visto;          // valor -> índice
    for (int j = 0; j < (int)v.size(); j++) {
        auto it = visto.find(alvo - v[j]);  // o complemento já apareceu?
        if (it != visto.end()) return {it->second, j};
        visto[v[j]] = j;
    }
    return {-1, -1};
}

ll subarrays_soma_k(const vector<int> &v, ll k) {
    unordered_map<ll, int> cnt;  // quantas vezes cada soma de prefixo apareceu
    cnt[0] = 1;                  // prefixo vazio
    ll pre = 0, resp = 0;
    for (int x : v) {
        pre += x;
        auto it = cnt.find(pre - k);  // prefixo anterior P com pre - P = k
        if (it != cnt.end()) resp += it->second;
        cnt[pre]++;
    }
    return resp;
}

vector<vector<string>> agrupa_anagramas(const vector<string> &ws) {
    map<string, vector<string>> grupos;  // chave canônica = letras ordenadas
    for (auto &w : ws) { string k = w; sort(k.begin(), k.end()); grupos[k].push_back(w); }
    vector<vector<string>> r;
    for (auto &[k, g] : grupos) r.push_back(g);
    return r;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    CHECA(frequencia({1, 1, 2})[1] == 2 && two_sum({2, 7, 11, 15}, 9) == make_pair(0, 1) &&
          two_sum({1}, 2).first == -1);
    for (int t = 0; t < 300; t++) {
        auto v = teste::vetor((int)sorteia(0, 15), -5, 5);
        ll k = sorteia(-6, 6), b = 0;
        for (size_t l = 0; l < v.size(); l++) {
            ll s = 0;
            for (size_t r = l; r < v.size(); r++)
                b += (s += v[r]) == k;
        }
        CHECA(subarrays_soma_k(v, k) == b);
    }
    CHECA(agrupa_anagramas({"amor", "roma", "ovo"}).size() == 2);
}
#endif
