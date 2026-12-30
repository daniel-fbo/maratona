// Tabela hash com endereçamento aberto
// custo: O(1) médio
// uso: Implementar conjunto à mão, tudo num vetor.
// cuidado: Remover não pode esvaziar a posição: marque uma lápide.
#include "../base.h"

// >>>
struct HashSetA {
    enum Est : char { VAZIO, OCUPADO, LAPIDE };
    vector<ll> K; vector<Est> E;
    int usados = 0, vivos = 0;                           // usados conta lápides (para o rehash)
    HashSetA(int M = 16) : K(M), E(M, VAZIO) {}
    size_t h(ll k) const { return (unsigned long long)(k * 0x9E3779B97F4A7C15ULL) % K.size(); }
    int acha(ll k) const {                               // posição de k ou -1
        size_t i = h(k);
        for (size_t t = 0; t < K.size(); t++, i = (i + 1) % K.size()) {  // linear: i+1
            if (E[i] == VAZIO) return -1;                // vazio verdadeiro: k não está
            if (E[i] == OCUPADO && K[i] == k) return i;  // lápide: só passa
        }
        return -1;
    }
    void rehash() {
        HashSetA nova(K.size() * 2);
        for (size_t i = 0; i < K.size(); i++) if (E[i] == OCUPADO) nova.insere(K[i]);
        *this = nova;  // lápides somem no rehash
    }
    bool insere(ll k) {
        if (acha(k) != -1) return false;
        if (2 * (usados + 1) > (int)K.size()) rehash();  // mantém alfa <= 0,5
        size_t i = h(k);
        while (E[i] == OCUPADO) i = (i + 1) % K.size();  // 1ª vaga (vazio ou lápide)
        if (E[i] == VAZIO) usados++;
        K[i] = k; E[i] = OCUPADO; vivos++;
        return true;
    }
    bool remove(ll k) {
        int i = acha(k);
        if (i == -1) return false;
        E[i] = LAPIDE; vivos--;  // NUNCA volta para VAZIO
        return true;
    }
    bool contem(ll k) const { return acha(k) != -1; }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    HashSetA h;
    set<ll> s;
    for (int t = 0; t < 5000; t++) {
        ll k = sorteia(-100, 100);
        if (sorteia(0, 2))
            CHECA(h.insere(k) == s.insert(k).second);
        else
            CHECA(h.remove(k) == (s.erase(k) > 0));
        ll q = sorteia(-100, 100);
        CHECA(h.contem(q) == (s.count(q) > 0));
    }
}
#endif
