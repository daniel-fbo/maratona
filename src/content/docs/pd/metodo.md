---
title: PD, o método
description: Achar o estado, a transição e a ordem, e reconhecer cada formato.
---

PD é força bruta que não repete conta. Serve quando os subproblemas se repetem e a resposta do todo usa só as **respostas** das partes, não como elas foram obtidas.

## Cinco perguntas

1. **Estado:** o que preciso saber do passado para decidir o futuro? Só isso.
2. **Significado:** complete a frase "dp[i][j] é...". Se não consegue, o estado está errado.
3. **Transição:** qual foi a última escolha? Tente todas.
4. **Base:** o menor caso, sem escolha.
5. **Ordem:** quem dp[i][j] usa já foi calculado?

**Custo** = número de estados × transições de cada um. Faça essa conta antes de escrever.

## Formatos

| Formato | dp[...] significa | Exemplos |
| --- | --- | --- |
| Prefixo | Melhor com os i primeiros | Escada, assaltante, [intervalos com peso](/maratona/pd/sequencias/) |
| Terminando em i | Melhor que **acaba** em i | [Kadane](/maratona/tecnicas/prefixos/), [LIS](/maratona/pd/sequencias/) |
| Capacidade | Melhor com capacidade w | [Mochila, troco](/maratona/pd/mochila/) |
| Dois prefixos | i de um, j do outro | [Edição, LCS](/maratona/pd/sequencias/) |
| Intervalo | Melhor em [l, r] | [Matrizes, palíndromo](/maratona/pd/intervalos-e-mascaras/) |
| Conjunto | Já usei a máscara m | [Caixeiro viajante](/maratona/pd/intervalos-e-mascaras/) |
| Dígitos | Prefixo de N, preso ou livre | [Contar números](/maratona/pd/intervalos-e-mascaras/) |
| Árvore | Subárvore de v, com ou sem v | [Conjunto independente](/maratona/pd/intervalos-e-mascaras/) |
| DAG | Melhor a partir de u | Maior caminho, abaixo |
| Última escolha | Os i primeiros, terminando com k | Pintar casas sem repetir cor |

## Recursão com memória ou tabela?

| Critério | Memória | Tabela |
| --- | --- | --- |
| Escrever | Mais direto: a recursão já é a transição | Precisa da ordem certa |
| Estados | Só os alcançáveis | Todos |
| Risco | Pilha funda; memória com -1 | Índice fora |
| Economizar memória | Difícil | Guarde só as últimas linhas |

```cpp
vector<ll> memo(n + 1, -1);                 // -1 = ainda não calculei
function<ll(int)> f = [&](int i) -> ll {
    if (i <= 1) return 1;                   // base
    ll &r = memo[i];                        // referência: guarda no fim
    if (r != -1) return r;
    return r = (f(i - 1) + f(i - 2)) % MOD; // última escolha: 1 ou 2 degraus
};
```

## Em DAG

Toda PD é um caminho num DAG: estados são vértices, transições são arestas.

<codigo id="pd/dag" />

## Quando dá errado

| Sintoma | Causa |
| --- | --- |
| Conta a mesma solução duas vezes | Escolhas em ordens diferentes: fixe uma ordem |
| Usa o mesmo item duas vezes | Laço da [mochila](/maratona/pd/mochila/) na direção errada |
| WA só em casos grandes | `INF` somado estourou, ou faltou módulo |
| Estados demais | Algum se calcula dos outros (soma total - soma de A) |
| Capacidade até 10⁹ | Inverta: dp[valor] = menor peso |

## Recuperar a escolha

Guarde de onde cada estado veio, ou refaça o caminho de trás para frente perguntando qual transição dá o valor guardado.

## Treino

<treino cses="1633 1637 1638 1746 2413 1680 1681" />
