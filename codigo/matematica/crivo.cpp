// Crivo com menor fator primo
// custo: O(n log log n)
// uso: Primos até uns 10⁷; fatorar muitos números rápido.
#include "../base.h"

// >>>
vector<int> crivo(int n) {  // menor fator primo de cada número (0/1 ficam 0)
    vector<int> mf(n + 1, 0);
    for (int i = 2; i <= n; i++)
        if (!mf[i])         // i é primo
            for (ll j = i; j <= n; j += i)
                if (!mf[j]) mf[j] = i;
    return mf;              // fatorar x: while (x > 1) { p = mf[x]; x /= p; }
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    auto mf = crivo(2000);
    for (int n = 2; n <= 2000; n++) {
        int d = 2;
        while (n % d)
            d++;
        CHECA(mf[n] == d);
    }
}
#endif
