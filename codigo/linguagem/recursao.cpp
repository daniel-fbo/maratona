// Recursão: fatorial, potência, Fibonacci e mdc
// custo: O(log n) a O(n)
// uso: Relembrar caso base, passo e memória.
#include "../base.h"

// >>>
ll fat(int n) { return n <= 1 ? 1 : n * fat(n - 1); }  // base: 0! = 1! = 1

ll pot(ll b, ll e, ll m) {                 // b^e mod m em O(log e)
    if (e == 0) return 1 % m;              // base
    ll h = pot(b, e / 2, m);               // resolve a metade
    h = h * h % m;                         // b^e = (b^(e/2))^2
    return (e % 2) ? h * (b % m) % m : h;  // expoente ímpar: mais um b
}

ll memo[100];                                  // 0 = ainda não calculado
ll fib(int n) {
    if (n < 2) return n;
    if (memo[n]) return memo[n];               // já sabe: devolve em O(1)
    return memo[n] = fib(n - 1) + fib(n - 2);  // calcula UMA vez: O(n) no total
}

ll mdc(ll a, ll b) { return b == 0 ? a : mdc(b, a % b); }  // = std::gcd
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    CHECA(fat(10) == 3628800 && pot(2, 10, 1000) == 24 && pot(3, 0, 1) == 0);
    CHECA(fib(90) == 2880067194370816120LL && mdc(84, 36) == 12);
}
#endif
