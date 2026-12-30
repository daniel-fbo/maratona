---
title: Truques que reaparecem
description: Contribuição, varredura, offline, blocos, invariantes e outras ideias curtas.
---

## Contribuição de cada elemento

Em vez de somar sobre todos os trechos, pergunte **em quantos trechos cada elemento entra**. O elemento i de um vetor de n (a partir de 0) está em `(i + 1) * (n - i)` trechos.

| Soma pedida | Contribuição |
| --- | --- |
| Soma de todos os trechos | `v[i] * (i + 1) * (n - i)` |
| Soma do máximo de cada trecho | Trechos em que v[i] é o maior: [pilha monotônica](/maratona/estruturas/pilha-e-fila/) |
| Soma das diferenças entre todos os pares | Ordenado: `v[i] * (2 * i - n + 1)` |
| Soma das distâncias numa árvore | Aresta que separa k de n - k: `k * (n - k)` |
| Soma do XOR de todos os pares | Por bit: `uns * zeros * 2^i` |

## Varredura

Ordene os eventos por x (ou tempo) e mantenha só o que está ativo.

<codigo id="tecnicas/varredura" />

| Evento | Empate no mesmo ponto |
| --- | --- |
| Intervalos fechados, [a, b] | Abre antes de fechar |
| Intervalos [a, b) | Fecha antes de abrir |
| Consulta junto com alteração | Leia o enunciado: a ordem muda a resposta |

## Offline: responder em outra ordem

Se todas as consultas são conhecidas antes, você escolhe a ordem.

| Ordem | Resolve |
| --- | --- |
| Pela ponta direita | Distintos em [l, r]: [Fenwick](/maratona/estruturas/intervalos/) com a última posição de cada valor |
| Por valor | "Quantos ≤ x em [l, r]": insira os valores em ordem |
| De trás para frente | Remoções viram inserções |
| Por blocos (Mo) | Trechos sem fórmula para juntar |

<codigo id="tecnicas/mo" />

## Blocos de tamanho √n

<codigo id="tecnicas/raiz" />

**Leves e pesados:** separe quem tem mais de √n ocorrências (no máximo √n deles) e trate cada grupo de um jeito. Vale para graus em grafos e para frequência de valores.

## Compressão

Só a ordem importa e os valores vão até 10⁹? Troque cada um pela posição entre os distintos: [código](/maratona/linguagem/stl/#c-limites).

## Invariantes

| Invariante | Mostra que |
| --- | --- |
| Paridade da soma | A operação muda a soma de 2 em 2: ímpar nunca vira par |
| XOR total | A troca não altera o XOR |
| Cor no tabuleiro | O dominó cobre uma casa de cada cor |
| Paridade de inversões | Uma troca qualquer muda a paridade: é o quebra-cabeça de 15 peças |
| MDC | Somar e subtrair não sai dos múltiplos do MDC |

## Outros

| Ideia | Quando |
| --- | --- |
| Casa dos pombos | n + 1 restos módulo n: dois são iguais, logo existe trecho com soma divisível por n |
| Duplicar o vetor | Problema circular vira linear em `v + v` |
| Vértice fictício | Uma origem ligada a todas as outras com peso 0 |
| Small to large | Sempre jogue o menor conjunto no maior: O(n log n) no total |
| Sorteio | Embaralhar evita o pior caso; hash sorteado evita teste maldoso |
| Extremos primeiro | O maior ou o menor elemento costuma ter destino obrigatório |
| Soma harmônica | `for i, for j múltiplo de i` é O(n log n), não O(n²) |
| Majoritário | Boyer-Moore: cancele pares diferentes, o que sobra é o candidato |

## Treino

<treino cses="1642 2163 1734 2169 1741 1737" />
