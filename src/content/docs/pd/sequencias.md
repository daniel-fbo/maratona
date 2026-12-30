---
title: Sequências
description: LIS, distância de edição, LCS e intervalos com peso.
---

## Maior subsequência crescente

Para cada tamanho, guarde o **menor final possível**. Final menor é mais fácil de continuar.

<visual nome="lis" />

<codigo id="pd/lis" />

| Variação | Mudança |
| --- | --- |
| Não decrescente | `upper_bound` no lugar de `lower_bound` |
| Decrescente | Inverta o vetor ou o sinal |
| Envelopes e caixas (duas dimensões) | Ordene por uma; empate na outra **decrescente**; LIS na segunda |
| Mínimo de sequências não crescentes que cobrem tudo | É o tamanho da maior crescente (Dilworth) |
| Mínimo de remoções para ordenar | n - LIS |
| Quantas LIS existem | [Fenwick](/maratona/estruturas/intervalos/) guardando (tamanho, quantidade) |

## Distância de edição e LCS

<visual nome="edicao" />

<codigo id="pd/alinhamento" />

| Problema | Relação |
| --- | --- |
| Só inserir e remover | n + m - 2 · LCS |
| LCS de duas permutações | Vira LIS: troque cada valor pela posição na outra |
| Menor texto que contém os dois como subsequência | n + m - LCS |
| Só o custo, textos de 10⁴ | Guarde duas linhas |

## Subsequência palíndroma

<codigo id="pd/palindromo" />

Contíguo é outro problema: [Manacher](/maratona/strings/palindromos/).

## Intervalos com peso

Ordene por fim. Para cada um: pular, ou pegar e somar o melhor que termina antes do começo dele.

<codigo id="pd/intervalos-ponderados" />

## Treino

<treino cses="1145 1639 3403 1140 1748 1073" />
