// Bloom filter
// custo: O(k) por operação
// uso: "Já vi isso?" com pouca memória, aceitando falso positivo.
#include "../base.h"

// >>>
struct Bloom {
    vector<uint64_t> bits;             // m bits em palavras de 64
    int m, k;
    Bloom(int m, int k) : bits((m + 63) / 64, 0), m(m), k(k) {}
    static uint64_t mix(uint64_t x) {  // splitmix64
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    void insere(uint64_t x) {
        uint64_t h1 = mix(x), h2 = mix(x ^ 0x5bd1e995) | 1;  // h2 ímpar
        for (int i = 0; i < k; i++) {
            uint64_t b = (h1 + i * h2) % m;    // i-ésima função hash
            bits[b >> 6] |= 1ULL << (b & 63);  // liga o bit b
        }
    }
    bool talvez(uint64_t x) const {
        uint64_t h1 = mix(x), h2 = mix(x ^ 0x5bd1e995) | 1;
        for (int i = 0; i < k; i++) {
            uint64_t b = (h1 + i * h2) % m;
            // um bit desligado: certeza que não
            if (!(bits[b >> 6] >> (b & 63) & 1)) return false;
        }
        return true;  // todos ligados: provavelmente sim
    }
};

// n = 10^6 itens e 1% de erro: m ≈ 9,6*n bits (~1,2 MB), k = 7
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    Bloom b(10000, 7);
    for (int i = 0; i < 1000; i++)
        b.insere(i * 7919ULL);
    int fp = 0;
    for (int i = 0; i < 1000; i++)
        CHECA(b.talvez(i * 7919ULL));
    for (int i = 0; i < 10000; i++)
        fp += b.talvez(1000000007ULL + i);
    CHECA(fp < 250);
}
#endif
