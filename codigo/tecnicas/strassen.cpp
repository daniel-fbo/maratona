// Strassen
// custo: O(n^2,807)
// uso: Questão de prova; em CP, o cúbico i-k-j ganha.
#include "../base.h"

// >>>
typedef vector<vector<ll>> mat;
mat soma(const mat &A, const mat &B, int s = 1) {  // A + s*B
    int n = A.size(); mat C(n, vector<ll>(n));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) C[i][j] = A[i][j] + s * B[i][j];
    return C;
}

mat mult_ing(const mat &A, const mat &B) {
    int n = A.size(); mat C(n, vector<ll>(n, 0));
    for (int i = 0; i < n; i++)
        for (int k = 0; k < n; k++)  // ordem i-k-j: amigável ao cache
            for (int j = 0; j < n; j++) C[i][j] += A[i][k] * B[k][j];
    return C;
}

mat strassen(const mat &A, const mat &B) {
    int n = A.size();
    if (n <= 64) return mult_ing(A, B);             // limiar
    int h = n / 2;
    auto bloco = [&](const mat &M, int r, int c) {  // pega o bloco (r, c) de M
        mat X(h, vector<ll>(h));
        for (int i = 0; i < h; i++)
            for (int j = 0; j < h; j++) X[i][j] = M[i + r * h][j + c * h];
        return X;
    };
    mat a = bloco(A, 0, 0), b = bloco(A, 0, 1), c = bloco(A, 1, 0), d = bloco(A, 1, 1);
    mat e = bloco(B, 0, 0), f = bloco(B, 0, 1), g = bloco(B, 1, 0), k = bloco(B, 1, 1);
    mat p1 = strassen(a, soma(f, k, -1));                // a(f - k)
    mat p2 = strassen(soma(a, b), k);                    // (a + b)k
    mat p3 = strassen(soma(c, d), e);                    // (c + d)e
    mat p4 = strassen(d, soma(g, e, -1));                // d(g - e)
    mat p5 = strassen(soma(a, d), soma(e, k));           // (a + d)(e + k)
    mat p6 = strassen(soma(b, d, -1), soma(g, k));       // (b - d)(g + k)
    mat p7 = strassen(soma(a, c, -1), soma(e, f));       // (a - c)(e + f)
    mat C11 = soma(soma(soma(p5, p4), p2, -1), p6);      // p5 + p4 - p2 + p6
    mat C12 = soma(p1, p2);                              // p1 + p2
    mat C21 = soma(p3, p4);                              // p3 + p4
    mat C22 = soma(soma(soma(p5, p1), p3, -1), p7, -1);  // p5 + p1 - p3 - p7
    mat C(n, vector<ll>(n));
    for (int i = 0; i < h; i++)
        for (int j = 0; j < h; j++) {
            C[i][j] = C11[i][j];     C[i][j + h] = C12[i][j];
            C[i + h][j] = C21[i][j]; C[i + h][j + h] = C22[i][j];
        }
    return C;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    int n = 128;
    mat A(n, vector<ll>(n)), C = A;
    for (auto& l : A)
        for (ll& x : l)
            x = sorteia(-9, 9);
    for (auto& l : C)
        for (ll& x : l)
            x = sorteia(-9, 9);
    CHECA(strassen(A, C) == mult_ing(A, C));
}
#endif
