// Fila com mínimo em O(1)
// custo: O(1) amortizado
// uso: Mínimo, mdc ou qualquer operação associativa numa janela que anda.
#include "../base.h"

// >>>
template <class T, class Op> struct FilaOp {  // agrega a fila inteira com uma operação
    Op op;
    vector<pair<T, T>> entra, sai;            // (valor, agregado da pilha até ali)
    FilaOp(Op op) : op(op) {}
    void push(T x) { entra.push_back({x, entra.empty() ? x : op(entra.back().second, x)}); }
    void pop() {
        if (sai.empty())  // vira a pilha: cada item passa 1 vez
            while (!entra.empty()) {
                T x = entra.back().first; entra.pop_back();
                sai.push_back({x, sai.empty() ? x : op(x, sai.back().second)});
            }
        sai.pop_back();
    }
    T total() const {  // pressupõe fila não vazia
        if (sai.empty()) return entra.back().second;
        if (entra.empty()) return sai.back().second;
        return op(sai.back().second, entra.back().second);
    }
};
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    auto op = [](string a, string b) { return a + b; };  // não comutativa: confere a ordem
    FilaOp<string, decltype(op)> f(op);
    deque<string> d;
    for (int t = 0; t < 2000; t++) {
        if (d.empty() || sorteia(0, 1)) {
            string c(1, char('a' + t % 26));
            f.push(c);
            d.push_back(c);
        } else {
            f.pop();
            d.pop_front();
        }
        if (!d.empty()) {
            string s;
            for (auto& c : d)
                s += c;
            CHECA(f.total() == s);
        }
    }
}
#endif
