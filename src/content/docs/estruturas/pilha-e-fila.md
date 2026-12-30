---
title: Pilha, fila e deque
description: Casar pares, próximo maior e máximo de janela em O(n).
---

| Estrutura | Sai primeiro | Uso típico |
| --- | --- | --- |
| Pilha | O último que entrou | Parênteses, desfazer, DFS |
| Fila | O primeiro que entrou | BFS, simulação |
| Deque | Qualquer das pontas | Janela, BFS 0-1 |

## Casar e avaliar

<codigo id="estruturas/parenteses" />

## Pilha monotônica

Guarde só quem ainda pode ser resposta. Um valor menor que o recém-chegado nunca mais será o "próximo maior" de ninguém.

<visual nome="pilha-monotonica" />

<codigo id="estruturas/pilha-monotonica" />

| Quero | Pilha (do fundo ao topo) | Desempilha enquanto |
| --- | --- | --- |
| Próximo maior | Não crescente | topo < x |
| Próximo menor | Não decrescente | topo > x |
| Anterior maior | Decrescente | topo ≤ x; o que sobrar no topo é a resposta |
| Anterior menor | Crescente | topo ≥ x; o que sobrar no topo é a resposta |

| Problema | Como cai aqui |
| --- | --- |
| Maior retângulo no histograma | Cada barra vai do anterior menor ao próximo menor |
| Maior retângulo de uns numa matriz | Histograma por linha: O(nm) |
| Soma dos mínimos de todo trecho | Cada valor é mínimo em (esq × dir) trechos; empate estrito de um lado só |
| Menor número tirando k dígitos | Desempilha enquanto o topo é maior e ainda há remoção |

## Janela

<codigo id="estruturas/janela-maximo" />

<codigo id="estruturas/fila-duas-pilhas" />

O mesmo deque acelera PD do tipo `dp[i] = min(dp[j]) + c[i]`, com j numa janela: de O(nk) para O(n).

## Vetor circular

<codigo id="estruturas/circular" />

Para girar um vetor sem mover nada, guarde um deslocamento e leia `v[(i + d) % n]`.

## Treino

<treino cses="1645 1142 1147 3221 1077 2064" />
