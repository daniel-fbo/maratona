// Busca binária na resposta
// custo: O(log(intervalo) * custo do teste)
// uso: Mínimo do máximo, máximo do mínimo, menor x que dá certo.
#include "../base.h"

// >>>
// menor x em [lo, hi] com ok(x) verdadeiro (pressupõe ok(hi) verdadeiro)
ll primeiro_ok(ll lo, ll hi, function<bool(ll)> ok) {
    while (lo < hi) {
        ll mid = lo + (hi - lo) / 2;  // nunca (lo+hi)/2 com valores grandes
        if (ok(mid)) hi = mid;        // mid serve: resposta <= mid
        else lo = mid + 1;            // mid não serve: resposta > mid
    }
    return lo;
}

// exemplo clássico: menor capacidade C de um caminhão para levar 'pesos' em <= d viagens,
// carregando em ordem (o mesmo molde resolve "dividir o vetor em k partes de soma máxima
// mínima")
bool cabe(const vector<int> &pesos, int d, ll C) {
    ll carga = 0; int viagens = 1;
    for (int p : pesos) {
        if (p > C) return false;
        if (carga + p > C) { viagens++; carga = 0; }  // não cabe: nova viagem
        carga += p;
    }
    return viagens <= d;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    for (int t = 0; t < 300; t++) {
        auto v = teste::vetor((int)sorteia(1, 12), 1, 9);
        int d = (int)sorteia(1, 5);
        ll s = accumulate(v.begin(), v.end(), 0LL), r = 1;
        while (!cabe(v, d, r))
            r++;
        CHECA(primeiro_ok(1, s, [&](ll c) { return cabe(v, d, c); }) == r);
    }
}
#endif
