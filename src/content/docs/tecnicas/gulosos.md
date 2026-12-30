---
title: Gulosos
description: Ordenar, escolher a melhor opção agora e nunca voltar atrás.
---

Quase todo guloso é: **ordene pelo critério certo e percorra uma vez**. O difícil é o critério, e a prova é a troca: mudar a escolha da solução ótima pela sua não piora.

| Problema | Critério | O que dá errado |
| --- | --- | --- |
| Mais intervalos sem conflito | Menor fim | Menor início ou menor duração |
| Mínimo de salas | Eventos em ordem de tempo | – |
| Menor atraso máximo | Menor prazo | Menor duração |
| Menor soma de esperas | Menor duração | Menor prazo |
| Tarefas com peso e duração | Maior peso / duração | Só o peso |
| Mochila com itens cortáveis | Maior valor / peso | Com itens inteiros, é [PD](/maratona/pd/mochila/) |
| Fundir dois a dois | Os dois menores | Fundir vizinhos: aí é [PD em intervalos](/maratona/pd/intervalos-e-mascaras/) |
| Maior número juntando textos | `a + b > b + a` | Ordem alfabética |

## Intervalos

<visual nome="intervalos" />

<codigo id="tecnicas/intervalos" />

<codigo id="tecnicas/salas" />

| Pergunta | Resposta |
| --- | --- |
| Quantos remover para não haver conflito? | n menos o máximo compatível |
| Mínimo de pontos que furam todos? | Ordene por fim; fure no fim do primeiro não furado |
| Cobrir [0, L] com o mínimo de intervalos? | Entre os que começam até aqui, pegue o que vai mais longe |
| Cada intervalo vale algo? | Não é guloso: [PD com busca binária](/maratona/pd/sequencias/) |

## Tarefas

<codigo id="tecnicas/atraso" />

<codigo id="tecnicas/caminhoneiro" />

**Guloso com arrependimento.** Quando a escolha pode se mostrar ruim depois, aceite tudo e guarde num heap; ao estourar o limite, devolva a pior. Resolve "máximo de cursos até o prazo" e "mínimo de paradas para abastecer".

## Itens e moedas

<codigo id="tecnicas/fracionaria" />

<codigo id="tecnicas/troco-guloso" />

## Fundir com custo mínimo

<codigo id="tecnicas/huffman" />

## Treino

<treino cses="1629 1619 1164 1630 1632 1074 2183 1631" />
