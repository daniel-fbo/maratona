// Criar objetos: pilha, new e ponteiros inteligentes
// custo: O(1)
// uso: Decidir onde o objeto mora e quem o apaga.
#include "../base.h"
#include "struct.cpp"

int main() {
    // >>>
    Ponto a(1, 2);           // 1. na pilha: some sozinho no fim do bloco (o mais comum)
    Ponto b = {3, 4};        //    mesmo efeito, outra sintaxe
    vector<Ponto> pts(10);   //    10 pontos (usa o construtor padrão (0, 0))
    pts.emplace_back(5, 6);  //    constrói direto dentro do vector

    Ponto *p = new Ponto(7, 8);  // 2. no heap com new: VOCÊ tem que dar delete
    p->x += 1;                   //    acessa por ponteiro com ->
    delete p;                    //    (new[] -> delete[])

    unique_ptr<Ponto> u = make_unique<Ponto>(9, 9);  // 3. ponteiro inteligente: delete automático
    shared_ptr<Ponto> s1 = make_shared<Ponto>(1, 1);
    shared_ptr<Ponto> s2 = s1;          //    shared: conta referências; apaga quando a última morre
    // <<<
    CHECA(a.x == 1 && b.y == 4 && pts.size() == 11 && u->x == 9 && s1.use_count() == 2);
}
