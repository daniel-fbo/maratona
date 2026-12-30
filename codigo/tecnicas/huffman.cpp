// Código de Huffman
// custo: O(n log n)
// uso: Juntar dois a dois com custo mínimo; compressão.
#include "../base.h"

// >>>
struct Huffman {
    struct No { ll f; int esq = -1, dir = -1; char c = 0; };
    vector<No> nos;
    map<char, string> codigo;
    ll custo = 0;                               // = soma das frequências internas
    Huffman(const map<char, ll> &freq) {
        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;  // (freq, nó)
        for (auto [c, f] : freq) {
            nos.push_back({f, -1, -1, c});
            pq.push({f, (int)nos.size() - 1});
        }
        // caso de 1 símbolo
        if (nos.size() == 1) { codigo[nos[0].c] = "0"; custo = nos[0].f; return; }
        while (pq.size() > 1) {
            auto [fa, a] = pq.top(); pq.pop();  // os dois menores
            auto [fb, b] = pq.top(); pq.pop();
            nos.push_back({fa + fb, a, b});
            custo += fa + fb;                   // cada junção desce a e b um nível
            pq.push({fa + fb, (int)nos.size() - 1});
        }
        gera(nos.size() - 1, "");
    }
    void gera(int u, string s) {  // esquerda = '0', direita = '1'
        if (nos[u].esq == -1) { codigo[nos[u].c] = s; return; }
        gera(nos[u].esq, s + "0");
        gera(nos[u].dir, s + "1");
    }
};

// só o custo (problema "juntar arquivos/cordas com custo mínimo"): heap + somar as junções
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    Huffman h({{'a', 45}, {'b', 13}, {'c', 12}, {'d', 16}, {'e', 9}, {'f', 5}});
    CHECA(h.custo == 224 && h.codigo['a'].size() == 1 && h.codigo['f'].size() == 4);
    Huffman u({{'x', 7}});
    CHECA(u.codigo['x'] == "0");
}
#endif
