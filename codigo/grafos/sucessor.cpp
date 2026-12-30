// Grafo funcional: pular k passos
// custo: O(n log k)
// uso: Cada vértice tem um só próximo; onde estou depois de k passos.
#include "../base.h"

// >>>
struct Pulos {
    vector<vector<int>> up;  // up[j][v] = onde v chega em 2^j passos
    Pulos(const vector<int> &prox, int LOG = 60) : up(LOG, prox) {
        for (int j = 1; j < LOG; j++)
            for (size_t v = 0; v < prox.size(); v++) up[j][v] = up[j - 1][up[j - 1][v]];
    }
    int anda(int v, ll k) const {
        for (int j = 0; k; j++, k >>= 1) if (k & 1) v = up[j][v];
        return v;
    }
};

// Floyd: tartaruga e lebre acham o ciclo com O(1) de memória
pair<int, int> ciclo(const vector<int> &prox, int s) {  // (passos até o ciclo, tamanho)
    int a = prox[s], b = prox[prox[s]];
    while (a != b) { a = prox[a]; b = prox[prox[b]]; }
    int ini = 0, tam = 1;
    for (a = s; a != b; a = prox[a], b = prox[b]) ini++;
    for (b = prox[a]; a != b; b = prox[b]) tam++;
    return {ini, tam};
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 200; t++) {
        int n = 9;
        auto p = teste::vetor(n, 0, n - 1);
        Pulos u(p);
        int s = (int)sorteia(0, n - 1), v = s;
        vector<int> visto(n, -1), c;
        for (int k = 0; k < 30; k++) {
            CHECA(u.anda(s, k) == v);
            if (visto[v] < 0)
                visto[v] = k;
            else if (c.empty())
                c = {visto[v], k - visto[v]};
            v = p[v];
        }
        CHECA(ciclo(p, s) == make_pair(c[0], c[1]));
    }
}
#endif
