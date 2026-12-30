---
title: Dois ponteiros e janela
description: Trechos contíguos e pares em O(n), com duas pontas que só avançam.
---

O laço de dentro parece O(n²), mas cada ponta anda no máximo n passos no total: O(n).

<visual nome="janela" />

## Janela que cresce e encolhe

<codigo id="tecnicas/janela" />

Funciona quando a condição é **monótona**: se um trecho já é ruim, todo trecho maior que o contém também é. Com números negativos a soma não é monótona: use [prefixo com mapa](/maratona/estruturas/conjuntos-e-mapas/).

## Contar trechos

<codigo id="tecnicas/janela-distintos" />

| Quero contar trechos com | Faça |
| --- | --- |
| No máximo k | Para cada r, some `r - l + 1` |
| Exatamente k | (no máximo k) - (no máximo k - 1) |
| Pelo menos k | total - (no máximo k - 1) |

## Pontas que se encontram

<codigo id="tecnicas/par-soma" />

| Variação | Como |
| --- | --- |
| Três números com soma alvo | Fixe um e rode os dois ponteiros no resto: O(n²) |
| Par mais próximo do alvo | Guarde a melhor diferença a cada passo |
| Juntar dois vetores ordenados | Um ponteiro em cada, avança o menor |
| Tirar repetidos no lugar | Um lê, o outro escreve |

## Treino

<treino cses="1084 1090 1640 1641 1141 1660 3420 2428" />
