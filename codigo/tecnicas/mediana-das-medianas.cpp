// Mediana das medianas
// custo: O(n) no pior caso
// uso: Prova de k-ésimo linear. Na prática, nth_element.
#include "../base.h"

// >>>
int mom_select(vector<int> v, int k) {  // k-ésimo menor (0-based) de v
    while (true) {
        int n = v.size();
        if (n <= 10) {                  // pequeno: ordena e pega
            sort(v.begin(), v.end());
            return v[k];
        }
        vector<int> med;  // 1. mediana de cada grupo de 5
        for (int i = 0; i < n; i += 5) {
            int f = min(i + 5, n);
            sort(v.begin() + i, v.begin() + f);
            med.push_back(v[i + (f - i - 1) / 2]);
        }
        int p = mom_select(med, (med.size() - 1) / 2);  // 2. mediana das medianas (recursão)
        vector<int> L, E, G;                            // 3. particiona em <, ==, >
        for (int x : v) (x < p ? L : x == p ? E : G).push_back(x);
        if (k < (int)L.size()) v = L;                   // 4. continua só no lado de k
        else if (k < (int)(L.size() + E.size())) return p;
        else { k -= L.size() + E.size(); v = G; }
    }
}

// na prática (média O(n), bem mais rápido): nth_element(v.begin(), v.begin() + k, v.end());
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 200; t++) {
        auto v = teste::vetor((int)sorteia(1, 80), 0, 30), w = v;
        sort(w.begin(), w.end());
        int k = (int)sorteia(0, (int)v.size() - 1);
        CHECA(mom_select(v, k) == w[k]);
    }
}
#endif
