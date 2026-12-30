---
title: Busca de padrão
description: KMP, Z, hash, trie e Aho-Corasick, e quando usar cada um.
---

| Tarefa | Use | Custo |
| --- | --- | --- |
| Um padrão no texto | KMP ou Z | O(n + m) |
| Períodos e bordas | KMP | O(n) |
| Prefixo comum com cada sufixo | Z | O(n) |
| Comparar trechos quaisquer | Hash | O(1) cada, depois de O(n) |
| Conjunto de palavras, prefixos | Trie | O(tamanho da palavra) |
| Muitos padrões de uma vez | Aho-Corasick | O(texto + padrões) |
| Muitas consultas no mesmo texto | [Suffix array ou autômato](/maratona/strings/sufixos/) | O(m) ou O(m log n) cada |

## KMP

Quando a comparação falha, a **borda** diz quanto do que já casou ainda serve. O texto nunca volta.

<visual nome="kmp" />

<codigo id="strings/kmp" />

| Quero | Com π |
| --- | --- |
| Todas as bordas | π[n-1], depois π[π[n-1] - 1], ... |
| Menor período | p = n - π[n-1] |
| s é um bloco repetido? | n divisível por p, com p < n |
| Quantas vezes cada prefixo aparece | Conte os π e propague pela borda |

## Função Z

<codigo id="strings/z" />

Para buscar, calcule Z de `padrão + "#" + texto` e procure valores iguais ao tamanho do padrão. O separador não pode existir em nenhum dos dois.

## Hash

<codigo id="strings/hash" />

| Uso | Como |
| --- | --- |
| Maior prefixo comum de dois sufixos | Busca binária no tamanho: O(log n) |
| Comparar trechos em ordem alfabética | Ache o prefixo comum e olhe a letra seguinte |
| Maior trecho que aparece duas vezes | Busca binária no tamanho com conjunto de hashes |
| É palíndromo? | Hash normal igual ao hash do texto invertido |
| Distintos de tamanho L | Conjunto com o hash de cada posição |

Módulo perto de 10⁹ com 10⁵ trechos já colide, pelo paradoxo do aniversário. Use 2⁶¹ - 1 e base sorteada.

## Trie

<visual nome="trie" />

<codigo id="strings/trie" />

<codigo id="strings/trie-xor" />

## Aho-Corasick

É o KMP em cima de uma trie: cada nó aponta para o maior sufixo dele que também começa algum padrão.

<codigo id="strings/aho-corasick" />

Com **PD** no autômato (posição, nó), conta textos que evitam ou contêm certos padrões.

## Treino

<treino cses="1753 1732 1733 1731 1112 2103 2102 1655" />
