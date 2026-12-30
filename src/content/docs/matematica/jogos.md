---
title: Jogos
description: Posições ganhadoras, Nim e números de Grundy.
---

Dois jogadores, jogadas alternadas, ambos perfeitos, quem não consegue jogar perde.

- Posição **perdedora**: toda jogada leva a uma ganhadora.
- Posição **ganhadora**: existe uma jogada que leva a uma perdedora.

## Roteiro

1. Calcule ganha ou perde para os pequenos com força bruta. Procure o padrão.
2. O jogo se divide em partes independentes? Use **Grundy**: cada parte vale um número e o total é o XOR.
3. Existe jogada que sempre mantém o adversário numa posição ruim (espelhar, completar até k + 1)? É a estratégia.

<codigo id="matematica/grundy" />

## Jogos conhecidos

| Jogo | Quem começa perde se |
| --- | --- |
| Nim (tirar quantos quiser de uma pilha) | XOR das pilhas = 0 |
| Tirar de 1 a k de uma pilha | n mod (k + 1) = 0 |
| Nim em que tirar a última **perde** | Todas ≤ 1: número ímpar de pilhas. Senão: XOR = 0 |
| Nim em escada | XOR das pilhas nos degraus ímpares = 0 |
| Tirar de duas pilhas o mesmo tanto, ou de uma só (Wythoff) | (⌊kφ⌋, ⌊kφ⌋ + k), φ = 1,618... |

**Jogada vencedora no Nim:** com X = XOR de tudo, ache a pilha p em que `(p ^ X) < p` e deixe-a com `p ^ X`.

## Quando há pontos

Sem perdedor fixo, cada um maximizando os próprios pontos: `dp[estado]` = maior **diferença** a favor de quem joga. `dp = max(ganho - dp[próximo])`. Exemplo: [tirar das pontas](/maratona/pd/intervalos-e-mascaras/).

## Treino

<treino cses="1729 1730 1098 1099 2207 2208 1097" />
