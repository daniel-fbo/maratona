// Trie
// custo: O(tamanho da palavra)
// uso: Prefixos, dicionário, autocompletar.
#include "../base.h"

// >>>
struct Trie {
    vector<array<int, 26>> nx;  // nx[nó][letra] = filho (0 = não existe)
    vector<int> passa, fim;     // passa = palavras com esse prefixo; fim = terminam aqui
    Trie() { novo(); }          // nó 0 = raiz
    int novo() { nx.push_back({}); passa.push_back(0); fim.push_back(0); return nx.size() - 1; }
    void insere(const string &s) {
        int u = 0;
        passa[u]++;
        for (char ch : s) {
            int c = ch - 'a';
            if (!nx[u][c]) { int v = novo(); nx[u][c] = v; }  // (novo() pode realocar nx)
            u = nx[u][c];
            passa[u]++;
        }
        fim[u]++;
    }
    int no_de(const string &s) const {  // nó do prefixo s, ou -1
        int u = 0;
        for (char ch : s) { u = nx[u][ch - 'a']; if (!u) return -1; }
        return u;
    }
    bool contem(const string &s) const { int u = no_de(s); return u != -1 && fim[u] > 0; }
    int com_prefixo(const string &p) const { int u = no_de(p); return u == -1 ? 0 : passa[u]; }
    void remove(const string &s) {  // pressupõe que s foi inserida
        int u = 0; passa[u]--;
        for (char ch : s) { u = nx[u][ch - 'a']; passa[u]--; }
        fim[u]--;                   // nós com passa == 0 ficam "mortos" (ok em CP)
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    Trie t;
    multiset<string> m;
    for (int i = 0; i < 2000; i++) {
        string w = teste::texto((int)sorteia(1, 4), 3);
        if (m.count(w) && sorteia(0, 1)) {
            t.remove(w);
            m.erase(m.find(w));
        } else {
            t.insere(w);
            m.insert(w);
        }
        string q = teste::texto((int)sorteia(1, 4), 3);
        int c = 0;
        for (auto& x : m)
            c += x.compare(0, q.size(), q) == 0;
        CHECA(t.contem(q) == (m.count(q) > 0) && t.com_prefixo(q) == c);
    }
}
#endif
