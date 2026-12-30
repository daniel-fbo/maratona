// Menor rotação
// custo: O(n)
// uso: Comparar strings circulares: colares iguais.
#include "../base.h"

// >>>
int menor_rotacao(const string &s) {        // índice onde começa a menor rotação
    int n = s.size(), i = 0, j = 1, k = 0;  // i e j = candidatos; k = letras iguais
    while (i < n && j < n && k < n) {
        char a = s[(i + k) % n], b = s[(j + k) % n];
        if (a == b) { k++; continue; }
        if (a > b) i += k + 1; else j += k + 1;  // o maior perde, e tudo que passou por ele
        if (i == j) j++;
        k = 0;
    }
    return min(i, j);
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 500; t++) {
        string s = teste::texto((int)sorteia(1, 12), 2), b = s;
        for (size_t i = 0; i < s.size(); i++)
            b = min(b, s.substr(i) + s.substr(0, i));
        int k = menor_rotacao(s);
        CHECA(s.substr(k) + s.substr(0, k) == b);
    }
}
#endif
