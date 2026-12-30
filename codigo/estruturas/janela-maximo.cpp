// Máximo de cada janela
// custo: O(n)
// uso: Máximo ou mínimo de todo trecho de tamanho k; otimizar PD.
#include "../base.h"

// >>>
vector<int> max_janela(const vector<int> &v, int k) {
    deque<int> dq;                                   // índices; v[dq] decrescente
    vector<int> r;
    for (int i = 0; i < (int)v.size(); i++) {
        // perderam para v[i] para sempre
        while (!dq.empty() && v[dq.back()] <= v[i]) dq.pop_back();
        dq.push_back(i);
        if (dq.front() <= i - k) dq.pop_front();     // saiu da janela [i-k+1, i]
        if (i >= k - 1) r.push_back(v[dq.front()]);  // frente = máximo da janela
    }
    return r;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 300; t++) {
        auto v = teste::vetor((int)sorteia(1, 20), 0, 9);
        int k = (int)sorteia(1, (int)v.size());
        vector<int> b;
        for (int i = 0; i + k <= (int)v.size(); i++)
            b.push_back(*max_element(v.begin() + i, v.begin() + i + k));
        CHECA(max_janela(v, k) == b);
    }
}
#endif
