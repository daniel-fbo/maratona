// Autômato de sufixos
// custo: O(n)
// uso: Contar ocorrências de qualquer substring; maior comum.
#include "../base.h"

// >>>
struct Automato {
    struct No { map<char, int> nx; int link = -1, len = 0; ll vezes = 0; };
    vector<No> t = {No()};
    int ult = 0;
    void add(char c) {
        int cur = t.size();
        t.push_back({{}, 0, t[ult].len + 1, 1});
        int p = ult;
        for (; p != -1 && !t[p].nx.count(c); p = t[p].link) t[p].nx[c] = cur;
        if (p != -1) {
            int q = t[p].nx[c];
            if (t[p].len + 1 == t[q].len) t[cur].link = q;
            else {  // clona q com o tamanho certo
                int cl = t.size();
                No copia = t[q];
                copia.len = t[p].len + 1; copia.vezes = 0;
                t.push_back(copia);
                for (; p != -1 && t[p].nx.count(c) && t[p].nx[c] == q; p = t[p].link)
                    t[p].nx[c] = cl;
                t[q].link = t[cur].link = cl;
            }
        }
        ult = cur;
    }
    Automato(const string &s) {
        for (char c : s) add(c);
        vector<int> o(t.size());
        iota(o.begin(), o.end(), 0);
        sort(o.begin(), o.end(), [&](int a, int b) { return t[a].len > t[b].len; });
        for (int v : o) if (t[v].link != -1) t[t[v].link].vezes += t[v].vezes;
    }
    ll ocorrencias(const string &p) const {  // 0 se p não aparece
        int u = 0;
        for (char c : p) {
            auto it = t[u].nx.find(c);
            if (it == t[u].nx.end()) return 0;
            u = it->second;
        }
        return t[u].vezes;
    }
    ll distintas() const {
        ll r = 0;
        for (size_t v = 1; v < t.size(); v++) r += t[v].len - t[t[v].link].len;
        return r;
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 300; t++) {
        string a = teste::texto((int)sorteia(1, 16), 2);
        int n = a.size();
        Automato m(a);
        map<string, int> d;
        for (int i = 0; i < n; i++)
            for (int j = i; j < n; j++)
                d[a.substr(i, j - i + 1)]++;
        CHECA(m.distintas() == (ll)d.size());
        for (auto& [s, q] : d)
            CHECA(m.ocorrencias(s) == q);
        CHECA(m.ocorrencias("abz") == 0);
    }
}
#endif
