---
title: Estruturas raras
description: Bloom, KD-tree, quadtree e heap de Fibonacci, e quando valem a pena.
---

| Estrutura | Vale a pena quando | Senão, use |
| --- | --- | --- |
| Bloom filter | A memória não guarda todos os elementos e um falso "sim" é aceitável | `unordered_set` |
| KD-tree | Vizinho mais próximo com muitos pontos espalhados | Varredura, ou força bruta até 10⁴ |
| Quadtree | Contar pontos em retângulos com inserção | [Fenwick 2D](/maratona/estruturas/intervalos/) offline |
| Heap de Fibonacci | Só em teoria | [`priority_queue`](/maratona/estruturas/heap/) |

## Bloom filter

<codigo id="estruturas/bloom" />

"Não" é certeza; "sim" é provável. Não permite remover.

## KD-tree

<codigo id="estruturas/kd-tree" />

## Quadtree

<codigo id="estruturas/quadtree" />

## Heap de Fibonacci

<codigo id="estruturas/fibonacci" fechado />

A constante é tão alta que o heap binário ganha em qualquer entrada de competição.
