// Endereço e conteúdo: & e *
// custo: O(1)
// uso: Lembrar o que cada símbolo faz.
#include "../base.h"

int main() {
    // >>>
    int x = 10;
    int *p = &x;       // p guarda o endereço de x
    *p = 20;           // escreve EM x através de p (agora x == 20)
    int **pp = &p;     // ponteiro para ponteiro: guarda o endereço de p
    **pp = 30;         // segue duas vezes: pp -> p -> x (agora x == 30)
    int *nada = NULL;  // NULL = "não aponta para ninguém"; nunca faça *nada
    // %p imprime endereço; sizeof(ptr) = 8 em 64 bits
    printf("%d %p %zu\n", x, (void *)p, sizeof(p));
    // <<<
    CHECA(x == 30 && *p == 30 && nada == NULL);
}
