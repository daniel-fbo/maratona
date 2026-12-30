---
title: Matrizes e álgebra linear
description: Recorrência com n enorme, sistemas lineares e base de XOR.
---

## Potência de matriz

Se o próximo estado é uma combinação linear fixa do atual, n passos são a matriz elevada a n.

<codigo id="matematica/matriz" />

| Problema | Matriz |
| --- | --- |
| F(n) = F(n-1) + F(n-2) | [[1, 1], [1, 0]] |
| F(n) = a·F(n-1) + b·F(n-2) + c | 3 × 3: guarde também a constante 1 |
| Soma dos n primeiros termos | Mais uma linha que acumula |
| Caminhos com exatamente k arestas | Adjacência elevada a k |
| Menor caminho com exatamente k arestas | Troque (+, ×) por (min, +) |
| PD com poucos estados e n até 10¹⁸ | Transições como matriz |

**Montar:** a linha i diz como o novo valor i se forma dos antigos. Custo k³ log n: k até uns 100.

## Sistema linear

<codigo id="matematica/gauss" />

| Resultado | Significa |
| --- | --- |
| Posto = variáveis | Uma solução |
| Posto < variáveis | Infinitas (módulo p: p elevado às livres) |
| Linha 0 = algo diferente de 0 | Nenhuma |

Com `double`, escolha como pivô o **maior valor absoluto** da coluna. Módulo 2, cada linha cabe num `bitset`: n³/64. Resolve "apagar todas as luzes".

## Base de XOR

É Gauss módulo 2: um conjunto mínimo de números que gera os mesmos XORs.

<codigo id="matematica/base-xor" />

| Quero | Como |
| --- | --- |
| Maior XOR de um subconjunto | Tente ligar cada bit, do maior para o menor |
| x é XOR de algum subconjunto? | Reduza x pela base: chega a 0? |
| Quantos XORs distintos | 2^dim |
| Maior XOR de caminho entre u e v | Base dos ciclos, começando em d[u] ^ d[v] |

## Treino

<treino cses="1722 1096 1723 1724 3154 3355 3191 3211" />
