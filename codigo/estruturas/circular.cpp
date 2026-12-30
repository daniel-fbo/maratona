// Vetor circular
// custo: O(1)
// uso: Fila ou deque de capacidade fixa; últimos k valores.
#include "../base.h"

// >>>
template <typename T>
struct Circular {
    vector<T> d;
    int ini = 0, n = 0;
    explicit Circular(int cap) : d(cap) {}
    int cap() const { return d.size(); }
    bool cheio() const { return n == cap(); }
    T &operator[](int i) { return d[(ini + i) % cap()]; }  // i-ésimo a partir da frente
    void push_back(const T &x) { d[(ini + n) % cap()] = x; n++; }  // pressupõe !cheio
    void push_front(const T &x) { ini = (ini - 1 + cap()) % cap(); d[ini] = x; n++; }
    T pop_front() { T x = d[ini]; ini = (ini + 1) % cap(); n--; return x; }
    T pop_back() { n--; return d[(ini + n) % cap()]; }
    // variação "sobrescreve o mais antigo" (últimos k valores):
    void push_sobrescreve(const T &x) { if (cheio()) pop_front(); push_back(x); }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    Circular<int> c(4);
    deque<int> d;
    for (int t = 0; t < 2000; t++) {
        int k = (int)sorteia(0, 3);
        if (k < 2 && !c.cheio()) {
            if (k)
                c.push_back(t), d.push_back(t);
            else
                c.push_front(t), d.push_front(t);
        } else if (k >= 2 && c.n) {
            if (k == 2) {
                CHECA(c.pop_front() == d.front());
                d.pop_front();
            } else {
                CHECA(c.pop_back() == d.back());
                d.pop_back();
            }
        }
    }
    for (int i = 0; i < 9; i++)
        c.push_sobrescreve(i);
    CHECA(c[0] == 5 && c[3] == 8);
}
#endif
