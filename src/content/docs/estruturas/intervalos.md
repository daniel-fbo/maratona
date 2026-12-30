---
title: Fenwick e sparse table
description: Consultas de trecho com pouco código.
---

## Qual estrutura

| Vetor muda? | Consulta | Use |
| --- | --- | --- |
| Não | Soma | [Prefixo](/maratona/tecnicas/prefixos/) |
| Não | Mínimo, máximo, MDC | Sparse table |
| Um ponto | Soma, contagem | Fenwick |
| Um ponto | Mínimo, máximo, qualquer | [Segment tree](/maratona/estruturas/segment-tree/) |
| Um trecho (+x) | Soma | Fenwick de intervalo ou segment tree com lazy |
| Um trecho | Qualquer | [Segment tree com lazy](/maratona/estruturas/segment-tree/) |

## Fenwick

`i & -i` é o maior bloco que termina em i. Somar pula para trás; alterar pula para a frente.

<visual nome="fenwick" />

<codigo id="estruturas/fenwick" />

| Truque | Como |
| --- | --- |
| Somar x em [l, r], ler um ponto | Fenwick sobre as diferenças: `add(l, x)`, `add(r + 1, -x)` |
| Contar menores à direita | Percorra do fim, contando valores comprimidos |
| k-ésimo menor | Desça pelas potências de 2 |
| Distintos em [l, r] | Offline por r: só a última ocorrência vale 1 |

<codigo id="estruturas/fenwick-intervalo" />

<codigo id="estruturas/fenwick-2d" />

## Sparse table

<codigo id="estruturas/sparse-table" />

Dois blocos de tamanho 2ᵏ cobrem qualquer trecho. Eles se sobrepõem, então só serve para operação em que **repetir não muda o resultado**: mínimo, máximo, MDC, AND, OR. Soma, não.

## Treino

<treino cses="1647 1648 1651 1739 1734 1749 1144" />
