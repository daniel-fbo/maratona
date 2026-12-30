---
title: Intervalos, máscaras, dígitos e árvores
description: PD em trechos, em conjuntos, nos dígitos de um número e em subárvores.
---

## Em intervalos

dp[l][r] resolve o trecho. Pergunte qual é a **última** operação: ela parte o trecho em dois independentes.

<codigo id="pd/intervalos" />

| Problema | O que fixar |
| --- | --- |
| Cortar a vara | O primeiro corte |
| Estourar balões | O **último** a estourar: os vizinhos dele ficam fixos |
| Juntar pedras vizinhas | A última junção |
| Remover blocos iguais | Se o primeiro sai sozinho ou junto com um igual adiante |
| Jogo de tirar das pontas | Quem joga: dp[l][r] = diferença a favor |

Percorra por **tamanho** crescente, ou l de trás para frente.

## Com máscara

<codigo id="pd/mascara" />

| Problema | Estado |
| --- | --- |
| Atribuir n tarefas a n pessoas | Só a máscara: a pessoa é o número de bits ligados |
| Visitar todos | (máscara, último) |
| Dividir em grupos com limite | (grupos usados, resto do último) como par, por máscara |
| Cobrir o tabuleiro com dominós | (coluna, máscara da borda) |
| Partir em grupos quaisquer | Submáscaras: O(3ⁿ) |

## Nos dígitos

<codigo id="pd/digitos" />

| Preciso | Acrescente ao estado |
| --- | --- |
| Divisível por k | Resto até aqui |
| Sem dois iguais seguidos | Último dígito e "já começou" |
| Só dígitos distintos | Máscara de 10 bits |
| Zeros à esquerda não contam | "Já começou" |

Conte em [a, b] como f(b) - f(a - 1).

## Em árvore

<codigo id="pd/arvore" />

| Problema | Estado em v |
| --- | --- |
| Conjunto independente | Com v, sem v |
| Emparelhamento máximo | v livre, v usado |
| Cobertura por vértices | Com v, sem v (aí todos os filhos entram) |
| Escolher k vértices ligados | dp[v][k], juntando filhos: O(n²) no total |
| Resposta para cada raiz | [Rerooting](/maratona/grafos/arvores/) |

## Treino

<treino cses="1097 1744 1653 2181 1690 2220 1130" />
