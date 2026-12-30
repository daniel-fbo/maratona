// Herança e polimorfismo
// custo: O(1)
// uso: Chamar o método certo por um ponteiro da base.
#include "../base.h"

// >>>
struct Forma {
    virtual double area() const = 0;  // "= 0": puramente virtual (Forma é abstrata)
    virtual string nome() const { return "forma"; }
    virtual ~Forma() = default;       // destrutor virtual sempre que houver herança
};

struct Ret : Forma {                                // Ret herda de Forma
    double l, a;
    Ret(double l, double a) : l(l), a(a) {}
    double area() const override { return l * a; }  // override: confere a assinatura
    string nome() const override { return "retangulo"; }
};

struct Circ : Forma {
    double r;
    explicit Circ(double r) : r(r) {}
    double area() const override { return M_PI * r * r; }
};

double soma_areas(const vector<unique_ptr<Forma>> &fs) {
    double s = 0;
    for (auto &f : fs) s += f->area();  // chama a area() certa de cada um
    return s;
}
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    vector<unique_ptr<Forma>> f;
    f.push_back(make_unique<Ret>(2, 3));
    f.push_back(make_unique<Circ>(1));
    CHECA(fabs(soma_areas(f) - 6 - M_PI) < 1e-12 && f[0]->nome() == "retangulo" &&
          f[1]->nome() == "forma");
}
#endif
