// Classe com encapsulamento
// custo: O(1)
// uso: Proteger uma regra: aqui, saldo nunca negativo.
#include "../base.h"

// >>>
class Conta {
private:
    string dono;
    ll saldo;              // ninguém de fora altera direto
    static int total;      // static: compartilhado por TODAS as contas
public:
    Conta(string d, ll s0) : dono(move(d)), saldo(s0) { total++; }
    ~Conta() { total--; }  // destrutor: chamado ao sair do escopo / delete
    bool saca(ll v) {      // a regra fica aqui dentro
        if (v <= 0 || v > saldo) return false;
        saldo -= v;
        return true;
    }
    void deposita(ll v) { if (v > 0) saldo += v; }
    ll getSaldo() const { return saldo; }  // "getter" só lê
    static int quantas() { return total; }
};

int Conta::total = 0;  // definição do membro static (fora da classe)
// <<<

#if !__INCLUDE_LEVEL__
int main() {
    Conta a("ana", 10);
    {
        Conta b("bia", 5);
        CHECA(Conta::quantas() == 2);
    }
    CHECA(Conta::quantas() == 1 && !a.saca(11) && a.saca(4) && a.getSaldo() == 6);
    a.deposita(3);
    CHECA(a.getSaldo() == 9);
}
#endif
