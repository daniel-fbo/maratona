// Hash contra teste maldoso
// custo: O(1) médio
// uso: unordered_map e unordered_set no Codeforces, ou com par de chave.
#include "../base.h"

// >>>
struct HashSeguro {
    static uint64_t splitmix64(uint64_t x) {  // mistura de bits de alta qualidade
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    size_t operator()(uint64_t x) const {
        static const uint64_t SEMENTE = chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + SEMENTE);  // semente diferente a cada execução
    }
    size_t operator()(pair<int, int> p) const {  // chave par -> junta em 64 bits
        return (*this)(((uint64_t)(uint32_t)p.first << 32) | (uint32_t)p.second);
    }
};

// uso: unordered_set<ll, HashSeguro> us;   unordered_map<pair<int,int>, int, HashSeguro> um;
//      us.reserve(1 << 20); us.max_load_factor(0.25);   // menos rehash, menos colisão
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    unordered_map<pair<int, int>, int, HashSeguro> m;
    unordered_set<ll, HashSeguro> s;
    for (int i = 0; i < 100; i++)
        for (int j = 0; j < 100; j++)
            m[{i, j}] = i * j;
    for (ll i = 0; i < 1000; i++)
        s.insert(i * 107897);
    CHECA(m.size() == 10000 && m[{7, 8}] == 56 && s.size() == 1000);
}
#endif
