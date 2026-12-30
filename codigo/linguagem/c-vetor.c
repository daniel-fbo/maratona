// Vetor é ponteiro
// custo: O(1) por acesso
// uso: Percorrer com ponteiro e passar subvetor para função.
#include "../base.h"

// >>>
int soma(const int *v, int n) {             // "int v[]" no parâmetro é o mesmo que "int *v"
    int s = 0;
    for (const int *p = v; p < v + n; p++)  // anda de elemento em elemento
        s += *p;                            // *p = elemento atual
    return s;
}

int conta_ate(const int *v, int n, int alvo) {
    const int *p = v;
    while (p < v + n && *p != alvo) p++;
    return (int)(p - v);  // diferença de ponteiros = nº de elementos entre eles
}

// a+2 = "sub-vetor" a partir de a[2]
// uso: int a[5] = {1,2,3,4,5}; soma(a, 5); soma(a + 2, 3);
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    int a[5] = {1, 2, 3, 4, 5};
    CHECA(soma(a, 5) == 15 && soma(a + 2, 3) == 12 && conta_ate(a, 5, 4) == 3 &&
          conta_ate(a, 5, 9) == 5);
}
#endif
