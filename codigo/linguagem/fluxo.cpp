// Condicionais e laços
// custo: O(n)
// uso: Relembrar a sintaxe de if, switch, for, while e do-while.
#include "../base.h"

// >>>
string classifica(int nota) {
    if (nota >= 90) return "A";  // primeiro teste verdadeiro ganha
    else if (nota >= 70) return "B";
    else return "C";
}

int sinal(ll x) { return (x > 0) - (x < 0); }  // -1, 0 ou 1 sem if

string dia(int d) {
    switch (d) {                                 // só para inteiros/char/enum
        case 0: case 6: return "fim de semana";  // vários casos, mesmo código
        case 1: return "segunda";
        default: return "dia útil";              // nenhum dos acima
    }  // sem return/break, "cai" no próximo case
}

// ternário: int maior = (a > b) ? a : b;
// && e || param cedo: if (i < n && v[i] > 0) nunca lê v[n]
ll demo_lacos(const vector<int> &v) {
    ll s = 0;
    for (int i = 0; i < (int)v.size(); i++) s += v[i];  // clássico (cast evita aviso de sinal)
    for (int x : v) s += x;                           // "para cada x em v" (cópia)
    for (int i = (int)v.size() - 1; i >= 0; i--) {}   // de trás para frente
    for (int i = 1; i <= 64; i *= 2) {}               // passos não unitários: 1, 2, 4, ..., 64
    int n = 12345, dig = 0;
    while (n > 0) { dig++; n /= 10; }                 // while: testa antes (pode rodar 0 vezes)
    int k = 0;
    do { k++; } while (k < 0);                        // do-while: roda pelo menos 1 vez
    for (int i = 0; i < 10; i++) {
        if (i % 2 == 0) continue;                     // pula para a próxima volta
        if (i > 7) break;                             // sai do laço
        s += i;                                       // soma 1, 3, 5, 7
    }
    bool achou = false;  // sair de 2 laços: flag (ou função com return)
    for (int i = 0; i < 3 && !achou; i++)
        for (int j = 0; j < 3; j++)
            if (i * j == 2) { achou = true; break; }
    return s + dig + k + achou;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    CHECA(classifica(95) == "A" && classifica(70) == "B" && classifica(3) == "C");
    CHECA(sinal(-5) == -1 && sinal(0) == 0 && sinal(9) == 1);
    CHECA(dia(6) == "fim de semana" && dia(1) == "segunda" && dia(3) == "dia útil");
    CHECA(demo_lacos({1, 2, 3}) == 6 + 6 + 16 + 5 + 1 + 1);
}
#endif
