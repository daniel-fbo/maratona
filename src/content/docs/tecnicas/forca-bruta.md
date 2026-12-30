---
title: Força bruta e backtracking
description: Testar tudo com ordem, cortar cedo e dividir a busca ao meio.
---

Se o limite deixa, a força bruta é a melhor solução: é curta e não precisa de prova. Também é o juiz do seu [stress test](/maratona/metodo/depurar/).

| Quantas opções | Total | Passa até |
| --- | --- | --- |
| Subconjuntos | 2ⁿ | n = 20 a 25 |
| Ordens | n! | n = 10 a 11 |
| Pares, trios | n², n³ | n = 5000, n = 500 |
| Cada item em um de k grupos | kⁿ | k = 3: n = 15 |
| Metade de cada lado | 2^(n/2) | n = 40 |

## Escolher e desfazer

O molde: escolha, chame, **desfaça**. O estado volta exatamente ao que era.

<codigo id="tecnicas/backtracking" />

<codigo id="tecnicas/rainhas" />

| Poda | Exemplo |
| --- | --- |
| Inviável | A soma já passou do alvo: volte. |
| Não alcança | Mesmo com tudo que resta, não supera o melhor. |
| Repetida | Valores iguais no mesmo nível: teste só o primeiro. |
| Simetria | Fixe a primeira escolha e multiplique no fim. |
| Ordem | Comece pela escolha com menos opções. |

## Dividir ao meio

<codigo id="tecnicas/meet-in-the-middle" />

Gere as somas de cada metade, ordene uma delas e procure o complemento da outra. Serve também para caminhos: metade a partir da origem, metade a partir do destino.

## Treino

<treino cses="1623 1622 1624 1628 1625" />
