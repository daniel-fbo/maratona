// Trie binária: maior XOR
// custo: O(bits) por operação
// uso: Maior XOR com um dos números guardados.
#include "../base.h"

// >>>
struct TrieXor {
    static const int B = 30;  // bits (valores < 2^30)
    vector<array<int, 2>> nx{ {0, 0} };
    void insere(int x) {
        int u = 0;
        for (int b = B - 1; b >= 0; b--) {  // do bit mais significativo para o menor
            int c = (x >> b) & 1;
            if (!nx[u][c]) { nx[u][c] = nx.size(); nx.push_back({0, 0}); }
            u = nx[u][c];
        }
    }
    int max_xor(int x) const {               // maior x ^ y entre os inseridos (guloso por bit)
        int u = 0, r = 0;
        for (int b = B - 1; b >= 0; b--) {
            int quero = ((x >> b) & 1) ^ 1;  // bit oposto dá 1 no XOR
            if (nx[u][quero]) { r |= 1 << b; u = nx[u][quero]; }
            else u = nx[u][quero ^ 1];
        }
        return r;
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    TrieXor t;
    vector<int> v;
    for (int i = 0; i < 300; i++) {
        int x = (int)sorteia(0, (1 << 30) - 1);
        t.insere(x);
        v.push_back(x);
        int q = (int)sorteia(0, (1 << 30) - 1), b = 0;
        for (int y : v)
            b = max(b, q ^ y);
        CHECA(t.max_xor(q) == b);
    }
}
#endif
