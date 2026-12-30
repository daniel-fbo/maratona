// Vetor dinâmico por dentro
// custo: O(1) amortizado no fim
// uso: Saber por que push_back é O(1) e quando invalida referências.
#include "../base.h"

// >>>
template <typename T>
class Vetor {
    T *d = nullptr;                            // dados
    int n = 0, cap = 0;                        // usados / reservados
    void cresce() {
        int nc = cap ? 2 * cap : 4;            // dobra: soma das cópias < 2n -> O(1) amortizado
        T *nd = new T[nc];
        for (int i = 0; i < n; i++) nd[i] = move(d[i]);  // move: evita cópia cara
        delete[] d;
        d = nd; cap = nc;
    }
public:
    Vetor() = default;
    ~Vetor() { delete[] d; }
    Vetor(const Vetor &) = delete;         // (cópia proibida para manter o exemplo curto)
    void push_back(const T &x) { if (n == cap) cresce(); d[n++] = x; }
    void pop_back() { n--; }
    T &operator[](int i) { return d[i]; }  // v[i] lê e escreve
    int size() const { return n; }
    void insert(int pos, const T &x) {     // O(n): abre espaço deslocando
        if (n == cap) cresce();
        for (int i = n; i > pos; i--) d[i] = move(d[i - 1]);
        d[pos] = x; n++;
    }
    void erase(int pos) {  // O(n): fecha o buraco
        for (int i = pos; i + 1 < n; i++) d[i] = move(d[i + 1]);
        n--;
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    Vetor<int> v;
    vector<int> w;
    for (int i = 0; i < 500; i++) {
        int k = (int)sorteia(0, 3), p = (int)sorteia(0, (int)w.size());
        if (k < 2 || w.empty()) {
            v.insert(p, i);
            w.insert(w.begin() + p, i);
        } else if (k == 2) {
            p %= w.size();
            v.erase(p);
            w.erase(w.begin() + p);
        } else {
            v.push_back(i);
            w.push_back(i);
        }
    }
    CHECA(v.size() == (int)w.size());
    for (int i = 0; i < v.size(); i++)
        CHECA(v[i] == w[i]);
}
#endif
