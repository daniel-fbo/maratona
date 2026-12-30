---
title: Depurar
description: O que conferir para cada veredito, e como achar o caso que quebra.
---

## Pelo veredito

| Veredito | Causas mais comuns | Primeiro teste |
| --- | --- | --- |
| WA no primeiro teste | Formato da saída, leitura errada | Compare com o exemplo, caractere por caractere. |
| WA depois | Estouro, caso de borda, guloso sem prova | [Stress test](#achar-o-caso-que-quebra) contra a força bruta. |
| TLE | Complexidade, `endl`, vetor copiado, laço infinito | Rode com o maior n possível e meça. |
| RE | Índice fora, recursão funda, divisão por zero | Compile com `-fsanitize=address,undefined`. |
| MLE | Matriz n × n com n = 10⁵, `long long` sem precisar | Some os bytes das estruturas. |
| Compile error no juiz | Versão do C++, nome que colide com a biblioteca | Escolha C++17 ou mais novo; renomeie `y1`, `next`, `count`. |
| Idleness limit | Interativo sem descarregar a saída | `endl` ou `cout.flush()` a cada pergunta. |

## Antes de enviar

| Confira | Pergunta |
| --- | --- |
| Estouro | Alguma soma, produto ou `n * (n - 1) / 2` passa de 2 · 10⁹? Use `1LL *`. |
| Vários casos | Limpou vetores, mapas e globais entre os casos? |
| Índices | Começa em 0 ou em 1? O fim entra ou não entra? |
| Leitura | Leu a entrada toda, mesmo quando já sabia a resposta? |
| Infinito | `INF` é maior que qualquer resposta, e `INF + peso` não estoura? |
| Módulo | Aplicou em toda soma e produto? Somou `MOD` depois de subtrair? |
| Decimal | Comparou `double` com `==`? Imprimiu casas suficientes? |
| Impossível | O -1 sai quando deve? |

## Compilar para achar erro

```bash
g++ -std=c++17 -O2 -g -Wall -Wextra -Wshadow \
    -fsanitize=address,undefined -D_GLIBCXX_DEBUG sol.cpp -o sol
```

| Opção | O que acusa |
| --- | --- |
| `-Wall -Wextra` | Variável sem valor, comparação de sinal diferente, `=` no lugar de `==`. |
| `-Wshadow` | Um `n` local que esconde o global. |
| `-fsanitize=address` | Acesso fora do vetor e uso depois de liberar, com a linha. |
| `-fsanitize=undefined` | Estouro de `int`, deslocamento inválido, divisão por zero. |
| `-D_GLIBCXX_DEBUG` | `v[n]` em `vector`, iterador inválido, `sort` com comparador errado. |

Fica bem mais lento: é para achar erro, não para medir tempo.

## Achar o caso que quebra

Uma solução lenta e óbvia, um gerador de casos pequenos e um laço. Quando as saídas diferem, você tem a menor prova do erro.

<codigo id="metodo/stress" />

<codigo id="metodo/gen" />

Mantenha n até uns 6 e valores até uns 10: caso pequeno se resolve no papel. Se nada quebrar, aumente aos poucos e force os extremos.

## Ver o que está acontecendo

<codigo id="metodo/depura" />

## Erros que custam caro

| Erro | O que acontece |
| --- | --- |
| `for (int i = 0; i < v.size() - 1; i++)` com v vazio | `size()` não tem sinal: 0 - 1 vira um número enorme. |
| `int m = (l + r) / 2` com valores até 2 · 10⁹ | Estoura. Use `l + (r - l) / 2`. |
| `1 << 40` | O 1 é `int`. Escreva `1LL << 40`. |
| Comparador com `<=` | `sort` pode quebrar: iguais precisam devolver `false`. |
| Apagar de um `set` durante o laço | O iterador morre. Use `it = s.erase(it)`. |
| Guardar `&v[0]` e dar `push_back` | O vetor pode mudar de lugar. |
| `if (m[k])` só para perguntar | Cria a chave k. Use `m.count(k)` ou `find`. |
| `pow(10, 18)` para inteiro | Volta em `double`, pode vir 1 a menos. Faça com laço. |
| `sqrt(n)` para inteiro grande | Ajuste depois: `while (r * r > n) r--;` e `while ((r + 1) * (r + 1) <= n) r++;`. |
