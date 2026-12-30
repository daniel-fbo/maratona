---
title: Como resolver
description: Um roteiro do enunciado ao código e o que fazer quando a ideia não vem.
---

## Roteiro

1. **Leia até o fim**, com atenção à saída e aos limites. Escreva em uma linha o que é pedido, sem a história.
2. **Faça os exemplos à mão.** Se não bate, você não entendeu o enunciado.
3. **Olhe o limite** e tire a complexidade que passa ([tabela](/maratona/metodo/limites/)).
4. **Pense na força bruta** e no custo dela. Se passa, é a resposta: escreva.
5. **Ache o desperdício**: o que a força bruta recalcula? É ali que entra prefixo, mapa, heap ou PD.
6. **Tente derrubar a ideia** com casos pequenos antes de escrever.
7. **Escreva**, teste os exemplos e os casos de borda, só então envie.

## Travou?

| Pergunta | O que costuma destravar |
| --- | --- |
| E se n fosse 1, 2 ou 3? | O padrão aparece nos pequenos. Escreva a força bruta e imprima as respostas. |
| E se eu ordenasse? | A ordem original importa mesmo? Se não, ordene. |
| E se eu fixasse uma variável? | Fixe o máximo, o último ou o do meio; o resto fica mais simples. |
| E de trás para frente? | Do fim para o começo, da remoção para a inserção, do alvo para a origem. |
| E se eu contasse o contrário? | Total menos os ruins. |
| E se eu soubesse a resposta? | Conferir é mais fácil? [Busca binária na resposta](/maratona/tecnicas/busca-binaria/). |
| Quanto cada elemento contribui? | Troque a ordem da soma: por elemento, não por trecho. |
| O que nunca muda? | Paridade, soma, XOR: um [invariante](/maratona/tecnicas/truques/) prova o impossível. |
| Que informação do passado importa? | Essa informação é o estado da [PD](/maratona/pd/metodo/). |
| Isso é um grafo? | Estados viram vértices, jogadas viram arestas. |
| Qual limite está estranho? | Valor até 100, k até 20, soma até 10⁵: o limite pequeno é a pista. |

## Guloso ou PD?

Procure um contraexemplo pequeno para o guloso. Se achar, é PD. Se não achar, tente provar por **troca**: pegue uma solução ótima qualquer e mostre que trocar a escolha dela pela sua não piora nada.

| Sinal | Aponta para |
| --- | --- |
| Uma escolha nunca atrapalha as outras | Guloso |
| Escolher agora muda o que dá para escolher depois | PD |
| Há uma ordem natural (por fim, por razão, por prazo) | Guloso |
| Cada item tem peso **e** valor, sem poder cortar | PD |
| n até 5000 ou capacidade até 10⁵ | PD |

## Provar que funciona

| Técnica | Como |
| --- | --- |
| Troca | A ótima pode virar a sua, passo a passo, sem piorar. |
| Invariante | Uma frase verdadeira antes e depois de cada volta do laço. |
| Indução | Vale para o pequeno e, valendo para n, vale para n + 1. |
| Contradição | Suponha uma resposta melhor e chegue a um absurdo. |
| Limite inferior | Mostre que ninguém faz com menos, e que você faz com isso. |

Em prova curta, o [stress test](/maratona/metodo/depurar/) contra a força bruta vale mais que uma prova formal.

## Casos de borda

- n = 1, n = 0, k = 0, k = n, k > n.
- Tudo igual; já ordenado; em ordem inversa.
- Tudo negativo; zeros; o maior valor possível em todas as posições.
- Grafo desconexo, com laço, com aresta repetida, com um vértice só.
- Resposta 0, resposta impossível (-1), resposta que passa de `int`.
