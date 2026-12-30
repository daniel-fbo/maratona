// k maiores, k listas e mediana
// custo: O(n log k)
// uso: Os três usos de heap que mais aparecem.
#include "../base.h"

// >>>
vector<int> k_maiores(const vector<int> &v, int k) {  // heap de MÍNIMO de tamanho k
    priority_queue<int, vector<int>, greater<int>> pq;
    for (int x : v) {
        pq.push(x);
        if ((int)pq.size() > k) pq.pop();  // descarta o menor dos k+1
    }
    vector<int> r;
    while (!pq.empty()) { r.push_back(pq.top()); pq.pop(); }
    return r;  // em ordem crescente
}

vector<int> intercala_k(const vector<vector<int>> &ls) {  // k listas ordenadas
    priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<>> pq;
    for (int i = 0; i < (int)ls.size(); i++)
        if (!ls[i].empty()) pq.push({ls[i][0], i, 0});    // (valor, lista, posição)
    vector<int> r;
    while (!pq.empty()) {
        auto [x, i, j] = pq.top(); pq.pop();
        r.push_back(x);
        // próximo da mesma lista
        if (j + 1 < (int)ls[i].size()) pq.push({ls[i][j + 1], i, j + 1});
    }
    return r;
}

struct Mediana {                                       // dois heaps: metade baixa e metade alta
    priority_queue<int> baixo;                         // máximo da metade de baixo
    priority_queue<int, vector<int>, greater<int>> alto;  // mínimo da metade de cima
    void add(int x) {
        if (baixo.empty() || x <= baixo.top()) baixo.push(x); else alto.push(x);
        // rebalanceia
        if (baixo.size() > alto.size() + 1) { alto.push(baixo.top()); baixo.pop(); }
        else if (alto.size() > baixo.size()) { baixo.push(alto.top()); alto.pop(); }
    }
    double get() const {  // baixo tem o mesmo tamanho ou 1 a mais
        if (baixo.size() > alto.size()) return baixo.top();
        return (baixo.top() + (double)alto.top()) / 2;
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    auto v = teste::vetor(50, 0, 99), w = v;
    sort(w.begin(), w.end());
    CHECA(k_maiores(v, 7) == vector<int>(w.end() - 7, w.end()));
    CHECA(intercala_k({{1, 4}, {}, {2, 3, 9}}) == vector<int>({1, 2, 3, 4, 9}));
    Mediana m;
    vector<int> u;
    for (int x : v) {
        m.add(x);
        u.push_back(x);
        sort(u.begin(), u.end());
        int n = u.size();
        CHECA(m.get() == (n % 2 ? u[n / 2] : (u[n / 2 - 1] + (double)u[n / 2]) / 2));
    }
}
#endif
