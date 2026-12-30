---
title: Busca binária
description: Em vetor ordenado e, mais importante, na própria resposta.
---

Serve sempre que uma pergunta de sim ou não muda **uma vez só**: `não não não sim sim sim`. O vetor ordenado é só o caso mais famoso.

<visual nome="busca-binaria" />

## Dois moldes

<codigo id="tecnicas/busca-moldes" />

| Molde | Meio | Move |
| --- | --- | --- |
| Primeiro verdadeiro | `lo + (hi - lo) / 2` | `hi = m` ou `lo = m + 1` |
| Último verdadeiro | `lo + (hi - lo + 1) / 2` | `lo = m` ou `hi = m - 1` |

Laço infinito? Quase sempre é `lo = m` com o meio arredondado para baixo.

## Na resposta

Troque "qual o menor x que funciona?" por "x funciona?". Se x funciona e x + 1 também, dá para buscar.

<codigo id="tecnicas/busca-resposta" />

| Enunciado | Pergunta de sim ou não |
| --- | --- |
| Dividir em k partes, menor soma máxima | Com limite x, quantas partes o guloso usa? |
| Colocar k itens o mais longe possível | Com distância x, cabem k? |
| Fabricar t produtos no menor tempo | Em x segundos, saem quantos? |
| k-ésimo menor de uma tabela implícita | Quantos valores são ≤ x? |
| Maior média de um trecho | Tirando x de cada um, sobra trecho com soma ≥ 0? |

**Limites da busca:** `lo` precisa ser um valor que pode ser resposta, e `hi` um que com certeza funciona. Cuidado com o estouro dentro do teste: some e pare assim que passar do alvo.

## Números reais e função com um pico

<codigo id="tecnicas/busca-real" />

Repita um número fixo de vezes (100 basta) em vez de `while (hi - lo > eps)`, que pode nunca terminar. A ternária pede uma função que só desce e depois só sobe; trechos planos no meio quebram.

## Treino

<treino cses="1620 1085 2422" />
