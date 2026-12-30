// Base dos testes de cada código do site. As páginas mostram só o trecho entre
// os marcadores >>> e <<<; o resto do arquivo existe para provar que funciona.
#pragma once
#ifdef __cplusplus
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

namespace teste {
inline mt19937_64 gerador(20261230);
/** Inteiro uniforme em [a, b]. */
inline ll sorteia(ll a, ll b) {
    return a + (ll)(gerador() % (unsigned long long)(b - a + 1));
}
inline vector<int> vetor(int n, ll a, ll b) {
    vector<int> v(n);
    for (int &x : v) x = (int)sorteia(a, b);
    return v;
}
inline string texto(int n, int letras) {
    string s(n, 'a');
    for (char &c : s) c = (char)('a' + sorteia(0, letras - 1));
    return s;
}
}  // namespace teste
using teste::sorteia;
#else
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#endif

#define CHECA(...)                                                       \
    do {                                                                 \
        if (!(__VA_ARGS__)) {                                            \
            fprintf(stderr, "%s:%d: falhou %s\n", __FILE__, __LINE__, #__VA_ARGS__); \
            exit(1);                                                     \
        }                                                                \
    } while (0)
