// Armadilhas de tipo
// custo: O(1)
// uso: Conferir estouro, divisão inteira, resto negativo e comparação de double.
#include "../base.h"

int main() {
    // >>>
    int a = 100000, b = 100000;
    ll errado = a * b;                        // ERRADO: a*b estoura em int ANTES de virar ll
    ll certo = 1LL * a * b;                   // 1LL força a conta em ll
    int media = (a + b) / 2;                  // ok aqui, mas lo + (hi - lo) / 2 evita estouro
    double d = 7 / 2;                         // 3.0 (divisão inteira!) -> use 7.0 / 2 = 3.5
    int teto = (7 + 2 - 1) / 2;               // teto de 7/2 sem double: (a + b - 1) / b = 4
    int resto = -7 % 3;                       // -1 em C++ (sinal do dividendo) -> ((x % m) + m) % m
    const ll INF = 1e18;                      // "infinito" para ll
    const int MOD = 1e9 + 7;                  // módulo clássico
    bool iguais = fabs(0.1 + 0.2 - 0.3) < 1e-9;  // nunca compare double com ==
    // <<<
    CHECA(certo == 10000000000LL && teto == 4 && resto == -1 && iguais && d == 3.0);
    (void)errado; (void)media;
    CHECA(INF > 0 && MOD > 0);
}
