// Suffix tree (Ukkonen)
// custo: O(n log σ)
// uso: Prova; em CP o suffix array ou o autômato resolvem.
#include "../base.h"

// >>>
struct SuffixTree {
    struct No {
        int l, r, pai, link = -1;  // aresta que chega: s[l..r)
        map<char, int> nx;
        No(int l = 0, int r = 0, int pai = -1) : l(l), r(r), pai(pai) {}
        int len() const { return r - l; }
        int &get(char c) { if (!nx.count(c)) nx[c] = -1; return nx[c]; }
    };
    struct Est { int v, pos; };             // posição: nó v, 'pos' letras dentro da aresta
    string s; int n; vector<No> t; int sz = 1; Est ptr{0, 0};
    Est anda(Est st, int l, int r) {        // anda a partir de st lendo s[l..r)
        while (l < r) {
            if (st.pos == t[st.v].len()) {  // fim da aresta: escolhe o filho
                st = {t[st.v].get(s[l]), 0};
                if (st.v == -1) return st;
            } else {
                if (s[t[st.v].l + st.pos] != s[l]) return {-1, -1};  // divergiu
                if (r - l < t[st.v].len() - st.pos) return {st.v, st.pos + r - l};
                l += t[st.v].len() - st.pos;
                st.pos = t[st.v].len();
            }
        }
        return st;
    }
    int divide(Est st) {  // cria nó no meio da aresta, se preciso
        if (st.pos == t[st.v].len()) return st.v;
        if (st.pos == 0) return t[st.v].pai;
        No v = t[st.v];
        int id = sz++;
        t[id] = No(v.l, v.l + st.pos, v.pai);
        t[v.pai].get(s[v.l]) = id;
        t[id].get(s[v.l + st.pos]) = st.v;
        t[st.v].pai = id;
        t[st.v].l += st.pos;
        return id;
    }
    int link(int v) {  // link de sufixo (calculado sob demanda)
        if (t[v].link != -1) return t[v].link;
        if (t[v].pai == -1) return 0;
        int to = link(t[v].pai);
        return t[v].link = divide(anda({to, t[to].len()}, t[v].l + (t[v].pai == 0), t[v].r));
    }
    void estende(int pos) {                        // acrescenta s[pos]
        while (true) {
            Est np = anda(ptr, pos, pos + 1);
            if (np.v != -1) { ptr = np; return; }  // já existia: regra 3, para
            int mid = divide(ptr);
            int folha = sz++;
            t[folha] = No(pos, n, mid);            // folha vai até o fim (n)
            t[mid].get(s[pos]) = folha;
            ptr.v = link(mid);
            ptr.pos = t[ptr.v].len();
            if (!mid) break;
        }
    }
    SuffixTree(const string &str) : s(str + '$'), n(s.size()), t(2 * s.size() + 2) {
        for (int i = 0; i < n; i++) estende(i);
    }
    bool contem(const string &p) const {  // p é substring? O(|p| log σ)
        int v = 0, pos = 0;
        for (char c : p) {
            if (pos == t[v].len()) {
                auto it = t[v].nx.find(c);
                if (it == t[v].nx.end() || it->second == -1) return false;
                v = it->second; pos = 0;
            }
            if (s[t[v].l + pos] != c) return false;
            pos++;
        }
        return true;
    }
    ll distintas() const {  // soma dos tamanhos das arestas (sem o '$')
        ll r = 0;
        for (int v = 1; v < sz; v++) {
            bool folha = true;
            for (auto &[c, u] : t[v].nx) if (u != -1) folha = false;
            r += t[v].len() - (folha ? 1 : 0);  // aresta de folha termina com '$'
        }
        return r;
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 300; t++) {
        string a = teste::texto((int)sorteia(1, 16), 2);
        SuffixTree s(a);
        set<string> d;
        int n = a.size();
        for (int i = 0; i < n; i++)
            for (int j = i; j < n; j++)
                d.insert(a.substr(i, j - i + 1));
        CHECA(s.distintas() == (ll)d.size());
        for (int q = 0; q < 20; q++) {
            string p = teste::texto((int)sorteia(1, 5), 2);
            CHECA(s.contem(p) == (a.find(p) != string::npos));
        }
    }
}
#endif
