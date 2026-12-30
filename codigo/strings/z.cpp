// Função Z
// custo: O(n)
// uso: Quanto de cada sufixo casa com o começo da string.
#include "../base.h"

// >>>
vector<int> zfunc(const string &s) {
    int n = s.size();
    vector<int> z(n, 0);
    for (int i = 1, l = 0, r = 0; i < n; i++) {  // [l, r) = caixa Z mais à direita
        if (i < r) z[i] = min(r - i, z[i - l]);  // reaproveita o que já sabe
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] > r) l = i, r = i + z[i];
    }
    return z;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 300; t++) {
        string a = teste::texto((int)sorteia(1, 20), 2);
        auto z = zfunc(a);
        for (size_t i = 1; i < a.size(); i++) {
            int k = 0;
            while (i + k < a.size() && a[k] == a[i + k])
                k++;
            CHECA(z[i] == k);
        }
    }
}
#endif
