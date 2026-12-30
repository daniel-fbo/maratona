---
title: Divisão e conquista
description: Partir ao meio, resolver cada lado e juntar, com o custo da recursão.
---

Três passos: **divida**, **resolva** cada parte e **junte**. A graça está em juntar rápido, contando o que cruza o meio.

## Quanto custa

`T(n) = a · T(n/b) + f(n)`: a chamadas, cada uma com n/b, e f(n) para juntar. Compare f(n) com n^(log_b a).

| Recorrência | Custo | Exemplo |
| --- | --- | --- |
| T(n/2) + 1 | O(log n) | Busca binária, potência rápida |
| T(n/2) + n | O(n) | `nth_element` |
| 2T(n/2) + 1 | O(n) | Montar segment tree |
| 2T(n/2) + n | O(n log n) | Merge sort |
| 2T(n/2) + n log n | O(n log² n) | Par mais próximo reordenando a cada nível |
| 3T(n/2) + n | O(n^1,585) | Karatsuba |
| 7T(n/2) + n² | O(n^2,807) | Strassen |
| 2T(n/2) + n² | O(n²) | Juntar caro demais: nada ganhou |

## Contar enquanto intercala

Ao pegar um elemento da direita, todos os que sobraram à esquerda são maiores que ele: são inversões.

<codigo id="tecnicas/inversoes" />

Alternativa: percorra da direita para a esquerda, somando num [Fenwick](/maratona/estruturas/intervalos/) quantos menores já apareceram.

## Outros usos

| Problema | O que cruza o meio |
| --- | --- |
| Maior soma de trecho | Melhor sufixo da esquerda + melhor prefixo da direita |
| [Par de pontos mais próximo](/maratona/matematica/geometria/) | Só a faixa a menos de d da divisória |
| Contar trechos com propriedade do máximo | Fixe de que lado está o máximo |
| Caminhos numa árvore | Os que passam pelo [centroide](/maratona/grafos/arvores/) |
| Consultas offline com remoção | Tempo dividido ao meio, com [Union-Find que desfaz](/maratona/estruturas/union-find/) |

## Multiplicar mais rápido

<codigo id="tecnicas/karatsuba" />

<codigo id="tecnicas/strassen" fechado />

Para polinômios grandes, a [NTT](/maratona/matematica/polinomios/) é bem mais rápida que Karatsuba.
