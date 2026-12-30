// Cache LRU com a STL
// custo: O(1) médio
// uso: Guardar os k usados mais recentemente.
#include "../base.h"

// >>>
struct LRU {
    size_t cap;
    list<pair<int, int>> l;                  // (chave, valor), recente na frente
    unordered_map<int, list<pair<int, int>>::iterator> onde;
    LRU(int cap) : cap(cap) {}
    int get(int k) {                         // -1 se não está
        auto it = onde.find(k);
        if (it == onde.end()) return -1;
        l.splice(l.begin(), l, it->second);  // move para a frente em O(1)
        return it->second->second;
    }
    void put(int k, int v) {
        if (get(k) != -1) { l.front().second = v; return; }
        if (l.size() == cap) { onde.erase(l.back().first); l.pop_back(); }
        l.push_front({k, v});
        onde[k] = l.begin();
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    LRU c(2);
    c.put(1, 1);
    c.put(2, 2);
    CHECA(c.get(1) == 1);
    c.put(3, 3);
    CHECA(c.get(2) == -1);
    c.put(4, 4);
    CHECA(c.get(1) == -1 && c.get(3) == 3 && c.get(4) == 4);
    c.put(3, 9);
    CHECA(c.get(3) == 9);
}
#endif
