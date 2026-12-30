// struct por ponteiro e const
// custo: O(1)
// uso: Evitar cópia e prometer que não altera.
#include "../base.h"

// >>>
typedef struct { char nome[32]; int nota; } aluno;

void imprime(const aluno *a) {            // const: a função não altera *a
    printf("%s %d\n", a->nome, a->nota);  // a->nota == (*a).nota
}

void bonus(aluno *a, int n) { for (int i = 0; i < n; i++) (a + i)->nota += 1; }

void tipos_de_const(void) {
    int x = 1, y = 2;
    const int *p1 = &x;        // ponteiro para int constante: *p1 = 5 é ERRO; p1 = &y pode
    int *const p2 = &x;        // ponteiro constante: p2 = &y é ERRO; *p2 = 5 pode
    const int *const p3 = &x;  // nada muda
    p1 = &y; *p2 = 5; (void)p1; (void)p3;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    aluno a[2] = {{"ana", 7}, {"bia", 8}};
    bonus(a, 2);
    imprime(a);
    tipos_de_const();
    CHECA(a[1].nota == 9);
}
#endif
