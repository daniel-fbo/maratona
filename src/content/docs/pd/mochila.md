---
title: Mochila e troco
description: Escolher itens com capacidade, contar formas e as variações pela ordem dos laços.
---

<visual nome="mochila" />

<codigo id="pd/mochila" />

## A direção do laço decide

| Laços | Significado |
| --- | --- |
| Item fora, w de **trás para frente** | Cada item uma vez (0/1) |
| Item fora, w de **frente para trás** | Item à vontade (ilimitada) |
| Valor fora, moeda dentro | Conta **ordens**: 1+2 e 2+1 são duas |
| Moeda fora, valor dentro | Conta **combinações**: 1+2 e 2+1 são uma |

De trás para frente, `dp[w - p]` ainda é o da linha anterior. De frente, já inclui o item atual.

## Troco

<codigo id="pd/selos" />

## Quantidades limitadas

<codigo id="pd/mochila-limitada" />

## Dá para somar exatamente x?

<codigo id="pd/soma-bitset" />

Se a soma total é S, há no máximo uns √(2S) tamanhos diferentes. Agrupar iguais dá O(S√S / 64).

## Variações

| Problema | Como |
| --- | --- |
| Dividir em dois grupos com menor diferença | Somas possíveis até S/2; pegue a maior |
| Capacidade até 10⁹, valores pequenos | dp[valor] = menor peso |
| n até 40, tudo grande | [Meet in the middle](/maratona/tecnicas/forca-bruta/) |
| Precisa encher exatamente | Comece com dp[0] = 0 e o resto -∞ |
| Item que depende de outro | Mochila em árvore, ou agrupe as combinações |
| Um de cada grupo | w por fora do laço das opções do grupo |
| Dois limites (peso e volume) | dp[w][v], os dois de trás para frente |

## Treino

<treino cses="1634 1635 1636 1158 1745 1093 1706" />
