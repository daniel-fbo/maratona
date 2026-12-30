// Matriz estática e vetor de strings
// custo: O(1) por acesso
// uso: Passar int m[R][C] ou argv para uma função.
#include "../base.h"

// >>>
#define C 4
int soma_matriz(int (*m)[C], int r) {  // m: ponteiro para linhas de C ints (= int m[][C])
    int s = 0;
    for (int i = 0; i < r; i++)
        for (int j = 0; j < C; j++) s += m[i][j];
    return s;
}

int maior_nome(char **nomes, int n) {  // vetor de ponteiros para char (como argv)
    int best = 0;
    for (int i = 1; i < n; i++)
        if (strlen(nomes[i]) > strlen(nomes[best])) best = i;
    return best;
}

// uso: int m[3][C]; soma_matriz(m, 3);
//      char *nomes[] = {"ana", "roberto", "li"}; maior_nome(nomes, 3); // -> 1
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    int m[3][C] = {{1, 2, 3, 4}, {5}};
    char* nomes[] = {"ana", "roberto", "li"};
    CHECA(soma_matriz(m, 3) == 15 && maior_nome(nomes, 3) == 1);
}
#endif
