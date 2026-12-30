---
title: Listas encadeadas
description: Inverter, achar o meio, detectar ciclo e remover em O(1).
---

Em competição quase nunca ganham do `vector`: percorrer salta pela memória. Valem para remover do meio com o nó na mão, e para prova.

| Operação | Vetor | Lista |
| --- | --- | --- |
| Acessar o i-ésimo | O(1) | O(i) |
| Inserir no começo | O(n) | O(1) |
| Remover, com o nó na mão | O(n) | O(1) na dupla |
| Percorrer | Rápido (cache) | Lento |

## Simples

<codigo id="estruturas/lista-simples" />

**Tartaruga e lebre:** uma anda 1, a outra 2. Se há ciclo, se encontram. Recomeçando uma do início e andando as duas de 1 em 1, o encontro é a entrada do ciclo. Vale para qualquer função repetida, sem guardar o caminho.

## Dupla

<codigo id="estruturas/lista-dupla" />

Com índices em vez de ponteiros: `ant[i]` e `prox[i]`. Remover i é `prox[ant[i]] = prox[i]; ant[prox[i]] = ant[i];`. Resolve de trás para frente "mediana ou vizinho enquanto elementos somem".

## Skip list

<codigo id="estruturas/skip-list" fechado />

## Treino

<treino cses="2162 2163 1749" />
