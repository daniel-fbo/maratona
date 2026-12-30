---
title: Prefixos e diferenças
description: Soma de trecho em O(1), alterações em massa e o melhor trecho contíguo.
---

## Soma de prefixo

`P[i]` é a soma dos i primeiros. A soma de [l, r] é `P[r + 1] - P[l]`: o que vai até r, menos o que vem antes de l.

<codigo id="tecnicas/prefixo" />

| Vale também para | Desfazer com |
| --- | --- |
| Soma | Subtração |
| XOR | O próprio XOR |
| Contagem de algo (vogais, pares, letra c) | Subtração |
| Produto módulo primo, sem zeros | Inverso modular |
| Mínimo e máximo | Não dá: use [sparse table](/maratona/estruturas/intervalos/) |

## Duas dimensões

<visual nome="prefixo-2d" />

<codigo id="tecnicas/prefixo-2d" />

## Diferenças: o caminho inverso

Marque onde o valor começa e onde deixa de valer; no fim, um prefixo espalha tudo.

<codigo id="tecnicas/diferencas" />

<codigo id="tecnicas/diferencas-2d" />

Se as alterações e as consultas vierem misturadas, o prefixo teria de ser refeito toda hora: passe para [Fenwick](/maratona/estruturas/intervalos/).

## Trecho de soma máxima

<codigo id="tecnicas/kadane" />

| Variação | Como |
| --- | --- |
| Trecho com pelo menos k elementos | Melhor `P[i] - min(P[j])`, com j ≤ i - k |
| Circular | Máximo entre Kadane e total - (menor trecho), cuidando do caso todo negativo |
| Submatriz máxima | Fixe duas linhas, some as colunas e rode Kadane: O(n²m) |
| Maior produto | Guarde o maior e o menor até aqui: negativo troca os dois |

## Contar com prefixos

Trechos com soma divisível por k: dois prefixos com o mesmo resto. Conte os restos e some `c * (c - 1) / 2`. O resto 0 já começa com 1, pelo prefixo vazio.

## Treino

<treino cses="1646 1643 1652 1661 1662 1644 1651" />
