---
title: Ordenação
description: Usar a ordenação da biblioteca e saber o que cada algoritmo faz por dentro.
---

## No dia a dia

<codigo id="tecnicas/ordena-stl" />

**Comparador:** responde "a vem antes de b?" e devolve `false` para iguais. Com `<=` o `sort` pode ler fora do vetor.

## Qual é qual

| Algoritmo | Melhor | Médio | Pior | Memória | Estável |
| --- | --- | --- | --- | --- | --- |
| Bubble | n | n² | n² | 1 | Sim |
| Selection | n² | n² | n² | 1 | Não |
| Insertion | n | n² | n² | 1 | Sim |
| Shell | n log n | Depende dos passos | n² ou menos | 1 | Não |
| Merge | n log n | n log n | n log n | n | Sim |
| Quick | n log n | n log n | n² | log n | Não |
| Heap | n log n | n log n | n log n | 1 | Não |
| Introsort (`sort`) | n log n | n log n | n log n | log n | Não |
| Timsort | n | n log n | n log n | n | Sim |
| Counting | n + k | n + k | n + k | k | Sim |
| Radix (d dígitos) | d(n + b) | d(n + b) | d(n + b) | n + b | Sim |
| Bucket | n | n | n² | n | Depende |

Por comparação, ninguém faz melhor que n log n no pior caso: há n! ordens e cada pergunta corta no máximo metade.

## Merge sort

<visual nome="merge-sort" />

<codigo id="tecnicas/merge" />

## Quick sort

<codigo id="tecnicas/quick" />

## k-ésimo menor

`nth_element` resolve em O(n) médio. A versão com garantia é a mediana das medianas:

<codigo id="tecnicas/mediana-das-medianas" fechado />

## Sem comparar

<codigo id="tecnicas/counting" />

<codigo id="tecnicas/radix" />

<codigo id="tecnicas/bucket" fechado />

## Para prova

<codigo id="tecnicas/ordena-simples" />

<codigo id="tecnicas/heap-sort" />

<codigo id="tecnicas/shell" fechado />

<codigo id="tecnicas/introsort" fechado />

<codigo id="tecnicas/timsort" fechado />

## O que a ordem revela

| Depois de ordenar | Fica fácil |
| --- | --- |
| Iguais ficam juntos | Contar distintos e repetidos |
| Menor diferença | Está entre vizinhos |
| Mediana | Ponto que minimiza a soma das distâncias |
| Emparelhar dois vetores | Menor com menor minimiza a soma das diferenças |
| Pontas opostas | [Dois ponteiros](/maratona/tecnicas/dois-ponteiros/) |

## Treino

<treino cses="1621 1074 2216 2168 1163" />
