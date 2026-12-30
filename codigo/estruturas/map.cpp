// map
// custo: O(log n)
// uso: Chave para valor, em ordem.
// cuidado: m[k] cria a chave k com valor zero; para consultar, use find ou count.
#include "../base.h"

int main() {
    // >>>
    map<string, int> idade;
    idade["ana"] = 20;                              // cria ou sobrescreve
    idade.insert({"bia", 22});                      // insert NÃO sobrescreve se já existe
    idade.emplace("caio", 19);
    int x = idade["zeca"];                          // CUIDADO: [] CRIA "zeca" com 0 se não existir!
    bool existe = idade.count("dani");              // consulta sem criar
    auto it = idade.find("ana");
    if (it != idade.end()) it->second++;            // it->first = chave, it->second = valor
    for (auto &[nome, id] : idade) cerr << nome << id;  // em ordem alfabética da chave
    auto primeiro = idade.begin()->first;           // menor chave
    idade.erase("zeca");
    auto lb = idade.lower_bound("b");               // 1ª chave >= "b"
    // <<<
    CHECA(x == 0 && !existe && idade["ana"] == 21 && primeiro == "ana" && lb->first == "bia" && idade.size() == 3);
}
