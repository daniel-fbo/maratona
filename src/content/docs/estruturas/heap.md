---
title: Heap
description: Tirar sempre o maior ou o menor, k maiores e mediana corrente.
---

## Usar

<codigo id="estruturas/priority-queue" />

A `priority_queue` devolve o **maior**. Para o menor, use `greater<>` ou guarde o valor negado.

| Operação | Custo |
| --- | --- |
| Ver o topo | O(1) |
| Inserir, tirar o topo | O(log n) |
| Montar a partir de um vetor | O(n) |
| Remover do meio, mudar prioridade | Não tem: remoção preguiçosa ou `set` |

## Padrões

<codigo id="estruturas/heap-padroes" />

| Padrão | Ideia |
| --- | --- |
| k maiores de n | Heap de **mínimo** com k elementos: o topo é o que sai |
| Juntar k listas ordenadas | Heap com o primeiro de cada |
| Mediana corrente | Máximo da metade menor, mínimo da metade maior |
| Simular eventos | Heap por tempo: o próximo a acontecer |
| Guloso com arrependimento | Aceite tudo; ao estourar, devolva o pior |
| k-ésima menor soma de pares | Heap com candidatos que só crescem |

## Remover qualquer um

<codigo id="estruturas/heap-remocao" />

## Por dentro

<visual nome="heap" />

<codigo id="estruturas/heap" fechado />

Montar é O(n), e não O(n log n), porque metade dos nós é folha e não desce nada.

## Treino

<treino cses="1164 1076 1163 1631 1630" />
