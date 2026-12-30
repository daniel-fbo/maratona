---
title: Sufixos
description: Suffix array, autômato e árvore de sufixos para perguntas sobre todas as substrings.
---

Toda substring é o começo de algum sufixo. Com os sufixos organizados, você responde sobre todas elas.

| Pergunta | Suffix array + LCP | Autômato |
| --- | --- | --- |
| Quantas substrings distintas | n(n + 1)/2 - soma do LCP | Soma de len[v] - len[link[v]] |
| p aparece? Quantas vezes? | Busca binária: O(m log n) | Anda pelas letras: O(m) |
| Maior que se repete | Maior LCP | Maior len com 2 ou mais ocorrências |
| Maior comum a dois textos | Junte com separador; LCP entre vizinhos de textos diferentes | Passe o segundo texto pelo autômato do primeiro |
| k-ésima em ordem | Direto na ordem | PD de quantas saem de cada estado |
| Aparece k vezes | Mínimo do LCP em janela de k - 1 | Contagem por estado |

## Suffix array

<codigo id="strings/suffix-array" />

O LCP de dois sufixos quaisquer é o **mínimo** do vetor LCP entre eles: some uma [sparse table](/maratona/estruturas/intervalos/).

## Autômato de sufixos

<codigo id="strings/automato" />

No máximo 2n estados. Cada estado reúne as substrings que terminam exatamente nas mesmas posições.

## Suffix tree

<codigo id="strings/suffix-tree" fechado />

## Treino

<treino cses="2105 2106 2107 2108 2109 2110" />
