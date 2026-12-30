---
title: Contagem e probabilidade
description: Combinações, inclusão-exclusão, Catalan e valor esperado.
---

## Qual fórmula

| Escolher k de n | Sem repetir | Podendo repetir |
| --- | --- | --- |
| Ordem importa | n! / (n - k)! | nᵏ |
| Ordem não importa | C(n, k) | C(n + k - 1, k) |

| Situação | Conta |
| --- | --- |
| Ordenar n itens com repetidos | n! / (a! · b! · ...) |
| Em volta de uma mesa | (n - 1)! |
| Distribuir n iguais em k caixas | C(n + k - 1, k - 1) |
| O mesmo, sem caixa vazia | C(n - 1, k - 1) |
| Caminhos na grade n × m, só direita e baixo | C(n + m, n) |
| Subconjuntos | 2ⁿ |
| Pares | n(n - 1)/2 |

<codigo id="matematica/combinacoes" />

| Identidade | O que diz |
| --- | --- |
| C(n, k) = C(n, n - k) | Simetria |
| C(n, k) = C(n-1, k-1) + C(n-1, k) | Pascal: para módulo não primo, n até 5000 |
| Soma de C(n, k) em k | 2ⁿ |
| Soma de C(i, k) para i de k a n | C(n + 1, k + 1) |
| Soma de C(a, i) · C(b, k - i) | C(a + b, k) |

## Inclusão-exclusão

"Pelo menos um" = soma dos sozinhos - soma dos pares + soma dos trios - ...

| Problema | Conta |
| --- | --- |
| Múltiplos de algum entre k primos | Percorra 2ᵏ máscaras, sinal pela paridade |
| Ninguém no próprio lugar | D(n) = (n - 1)(D(n - 1) + D(n - 2)); D(0) = 1, D(1) = 0 |
| Funções que atingem todos os k | Soma de (-1)ⁱ · C(k, i) · (k - i)ⁿ |
| Pares com mdc 1 | Para cada d, pares múltiplos de d, com o sinal de Möbius |

## Catalan

1, 1, 2, 5, 14, 42, 132, ... `Cat(n) = C(2n, n) / (n + 1)`.

Conta sequências de parênteses certas com n pares, árvores binárias com n nós, triangulações de um polígono de n + 2 lados e caminhos que não cruzam a diagonal. Se a soma nunca pode ficar negativa, desconfie dele.

## Com simetria

**Burnside:** o número de configurações diferentes é a média, sobre todas as simetrias, de quantas ficam iguais. Colares de n contas e k cores, contando rotações: `(1/n) · soma de k^mdc(i, n)`, i de 1 a n.

## Probabilidade

| Ideia | Uso |
| --- | --- |
| E[X + Y] = E[X] + E[Y] | Vale mesmo sem independência: some um indicador por elemento |
| Indicador | E[quantos] = soma das probabilidades de cada um |
| Chance p por tentativa | Espera de 1/p tentativas |
| Colecionar n figurinhas | n · (1 + 1/2 + ... + 1/n) |
| Estado que volta a si mesmo | Isole: E = 1 + p·E + ... e resolva; com ciclos, [Gauss](/maratona/matematica/matrizes/) |
| E[máximo] | Soma de P(máximo ≥ k), k a partir de 1 |

Resposta "p/q módulo M" é `p * inv(q) % M`.

## Treino

<treino cses="1079 1715 1716 1717 2064 2187 2209 2210 1725 1726 1727 1728" />
