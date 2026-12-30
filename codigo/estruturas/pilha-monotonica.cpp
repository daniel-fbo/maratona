// Pilha monotônica
// custo: O(n)
// uso: Próximo maior ou menor; maior retângulo no histograma.
// cuidado: Guarde índices, não valores.
#include "../base.h"

// >>>
vector<int> proximo_maior(const vector<int> &v) {    // índice do próximo > v[i], ou -1
    int n = v.size();
    vector<int> r(n, -1);
    stack<int> st;                                   // índices com valores decrescentes
    for (int i = 0; i < n; i++) {
        while (!st.empty() && v[st.top()] < v[i]) {  // v[i] é o "próximo maior" deles
            r[st.top()] = i;
            st.pop();
        }
        st.push(i);
    }
    return r;
}

ll maior_retangulo(const vector<int> &h) {
    ll best = 0;
    stack<int> st;                                  // alturas crescentes
    int n = h.size();
    for (int i = 0; i <= n; i++) {
        int cur = (i == n) ? 0 : h[i];              // altura 0 no fim esvazia a pilha
        while (!st.empty() && h[st.top()] >= cur) {
            ll alt = h[st.top()]; st.pop();
            int esq = st.empty() ? -1 : st.top();   // primeira barra menor à esquerda
            best = max(best, alt * (i - esq - 1));  // largura entre as duas menores
        }
        st.push(i);
    }
    return best;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 300; t++) {
        auto v = teste::vetor((int)sorteia(1, 15), 0, 9);
        int n = v.size();
        auto r = proximo_maior(v);
        ll b = 0;
        for (int i = 0; i < n; i++) {
            int j = i + 1;
            while (j < n && v[j] <= v[i])
                j++;
            CHECA(r[i] == (j < n ? j : -1));
            int m = INT_MAX;
            for (int k = i; k < n; k++)
                m = min(m, v[k]), b = max(b, (ll)m * (k - i + 1));
        }
        CHECA(maior_retangulo(v) == b);
    }
}
#endif
