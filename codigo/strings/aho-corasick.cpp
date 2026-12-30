// Aho-Corasick
// custo: O(texto + soma dos padrões)
// uso: Contar muitos padrões num texto de uma vez.
#include "../base.h"

// >>>
struct Aho {
    vector<array<int, 26>> nx;
    vector<int> link, ordem, no;  // no[i] = nó do padrão i
    Aho() : nx(1), link(1, 0) {}
    void insere(const string &p) {
        int u = 0;
        for (char ch : p) {
            int c = ch - 'a';
            if (!nx[u][c]) { nx[u][c] = nx.size(); nx.push_back({}); link.push_back(0); }
            u = nx[u][c];
        }
        no.push_back(u);
    }
    void monta() {  // BFS: link = maior sufixo que é prefixo
        for (int c = 0; c < 26; c++) if (nx[0][c]) ordem.push_back(nx[0][c]);
        for (size_t i = 0; i < ordem.size(); i++) {
            int u = ordem[i];
            for (int c = 0; c < 26; c++) {
                int v = nx[u][c];
                if (v) { link[v] = nx[link[u]][c]; ordem.push_back(v); }
                else nx[u][c] = nx[link[u]][c];  // completa o autômato
            }
        }
    }
    vector<ll> conta(const string &txt) {  // ocorrências de cada padrão
        vector<ll> f(nx.size(), 0);
        int u = 0;
        for (char ch : txt) f[u = nx[u][ch - 'a']]++;
        for (size_t i = ordem.size(); i-- > 0; ) f[link[ordem[i]]] += f[ordem[i]];
        vector<ll> r;
        for (int v : no) r.push_back(f[v]);
        return r;
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 200; t++) {
        Aho a;
        vector<string> p((int)sorteia(1, 6));
        for (auto& x : p) {
            x = teste::texto((int)sorteia(1, 4), 2);
            a.insere(x);
        }
        a.monta();
        string s = teste::texto(40, 2);
        auto r = a.conta(s);
        for (size_t i = 0; i < p.size(); i++) {
            ll c = 0;
            for (size_t j = 0; j + p[i].size() <= s.size(); j++)
                c += s.compare(j, p[i].size(), p[i]) == 0;
            CHECA(r[i] == c);
        }
    }
}
#endif
