---
title: Glossário
description: Siglas e termos de programação competitiva em uma linha.
---

Procure com `Ctrl K` ou filtre aqui.

<filtro />

## Provas e juízes

| Termo | O que é | Onde aparece |
| --- | --- | --- |
| AC | Accepted: passou em todos os testes. | [Competição](/maratona/metodo/competicao/) |
| Caso de borda | Entrada no limite do permitido: vazio, um só, tudo igual, o maior. | [Como resolver](/maratona/metodo/como-resolver/) |
| Constante | O fator que o O esconde. Dois algoritmos O(n log n) podem diferir 10 vezes. | [Limites](/maratona/metodo/limites/) |
| Editorial | Explicação oficial da solução, publicada depois da prova. | [Treinar](/maratona/metodo/competicao/) |
| Hack | No Codeforces, enviar um caso que derruba a solução de alguém. | [Hash seguro](/maratona/estruturas/conjuntos-e-mapas/) |
| Interativo | Problema em que o programa conversa com o juiz. | [Interativo](/maratona/metodo/competicao/) |
| Juiz | Sistema que compila e testa o seu envio. | Codeforces, CSES, Beecrowd |
| MLE | Memory Limit Exceeded: usou memória demais. | [Memória](/maratona/metodo/limites/) |
| Offline | Ler todas as consultas antes e responder na ordem que convém. | [Truques](/maratona/tecnicas/truques/) |
| Online | Responder cada consulta antes de ver a próxima. | [Segment tree persistente](/maratona/estruturas/segment-tree/) |
| RE | Runtime Error: o programa caiu. | [Depurar](/maratona/metodo/depurar/) |
| Stress test | Comparar a solução com uma força bruta em casos sorteados. | [Depurar](/maratona/metodo/depurar/) |
| TLE | Time Limit Exceeded: passou do tempo. | [Depurar](/maratona/metodo/depurar/) |
| Upsolving | Resolver depois da prova o que não saiu durante. | [Treinar](/maratona/metodo/competicao/) |
| WA | Wrong Answer: resposta errada em algum teste. | [Depurar](/maratona/metodo/depurar/) |

## Ideias

| Termo | O que é | Onde aparece |
| --- | --- | --- |
| Amortizado | Custo médio garantido ao longo de muitas operações, mesmo que uma seja cara. | `push_back`, [Union-Find](/maratona/estruturas/union-find/) |
| Backtracking | Escolher, testar o resto e desfazer a escolha. | [Força bruta](/maratona/tecnicas/forca-bruta/) |
| Busca na resposta | Busca binária no valor pedido, testando "dá com x?". | [Busca binária](/maratona/tecnicas/busca-binaria/) |
| Compressão | Trocar valores grandes pela posição entre os distintos. | [STL](/maratona/linguagem/stl/) |
| Contribuição | Somar por elemento, e não por trecho. | [Truques](/maratona/tecnicas/truques/) |
| Divisão e conquista | Partir, resolver cada parte e juntar. | [Divisão e conquista](/maratona/tecnicas/divisao-e-conquista/) |
| Estado | O mínimo que é preciso saber do passado para decidir o futuro. | [PD](/maratona/pd/metodo/) |
| Força bruta | Testar todas as possibilidades. | [Força bruta](/maratona/tecnicas/forca-bruta/) |
| Guloso | Escolher o melhor agora e nunca voltar atrás. | [Gulosos](/maratona/tecnicas/gulosos/) |
| Invariante | Algo que nenhuma operação muda. | [Truques](/maratona/tecnicas/truques/) |
| Janela deslizante | Trecho cujas pontas só avançam. | [Dois ponteiros](/maratona/tecnicas/dois-ponteiros/) |
| Lazy | Adiar uma alteração até alguém precisar dela. | [Segment tree](/maratona/estruturas/segment-tree/) |
| Máscara | Inteiro cujos bits dizem quem está no conjunto. | [Bits](/maratona/tecnicas/bits/) |
| Memória (memoização) | Guardar a resposta de cada chamada para não repetir. | [PD](/maratona/pd/metodo/) |
| Monótono | Que só cresce ou só decresce; muda de "não" para "sim" uma vez só. | [Busca binária](/maratona/tecnicas/busca-binaria/) |
| Poda | Abandonar cedo um ramo que não pode dar resposta. | [Força bruta](/maratona/tecnicas/forca-bruta/) |
| Small to large | Juntar sempre o menor conjunto no maior. | [Árvores](/maratona/grafos/arvores/) |
| Subproblema | Versão menor do mesmo problema. | [PD](/maratona/pd/metodo/) |
| Varredura | Percorrer eventos ordenados mantendo o que está ativo. | [Truques](/maratona/tecnicas/truques/) |

## Estruturas

| Termo | O que é | Onde aparece |
| --- | --- | --- |
| BIT | Outro nome da árvore de Fenwick. | [Fenwick](/maratona/estruturas/intervalos/) |
| Bitset | Vetor de bits que opera de 64 em 64. | [Mochila](/maratona/pd/mochila/) |
| Colisão | Duas chaves com o mesmo hash. | [Hash](/maratona/estruturas/conjuntos-e-mapas/) |
| Deque | Fila que aceita entrada e saída nas duas pontas. | [Pilha e fila](/maratona/estruturas/pilha-e-fila/) |
| DSU | Disjoint Set Union, o mesmo que Union-Find. | [Union-Find](/maratona/estruturas/union-find/) |
| Heap | Árvore em vetor com o menor (ou maior) sempre no topo. | [Heap](/maratona/estruturas/heap/) |
| Pilha monotônica | Pilha mantida em ordem, tirando quem deixou de importar. | [Pilha e fila](/maratona/estruturas/pilha-e-fila/) |
| RMQ | Range Minimum Query: mínimo de um trecho. | [Sparse table](/maratona/estruturas/intervalos/) |
| Rotação | Troca local que muda a altura sem mudar a ordem. | [Árvores de busca](/maratona/estruturas/arvores-de-busca/) |
| Sentinela | Elemento falso na ponta, para não tratar o vazio à parte. | [Listas](/maratona/estruturas/listas/) |
| TAD | Tipo abstrato de dados: o que a estrutura faz, sem dizer como. | Pilha, fila, dicionário |
| Trie | Árvore de prefixos: cada aresta é uma letra. | [Strings](/maratona/strings/busca-de-padrao/) |

## Grafos

| Termo | O que é | Onde aparece |
| --- | --- | --- |
| Aresta de retorno | Aresta que volta a um ancestral na DFS: indica ciclo. | [Pontes](/maratona/grafos/ordem-e-componentes/) |
| Articulação | Vértice cuja remoção desconecta o grafo. | [Pontes](/maratona/grafos/ordem-e-componentes/) |
| Bipartido | Grafo que se pinta com duas cores sem vizinhos iguais. | [Buscas](/maratona/grafos/buscas/) |
| Centroide | Vértice que, removido, deixa pedaços com até metade da árvore. | [Árvores](/maratona/grafos/arvores/) |
| Componente conexa | Grupo em que todos se alcançam. | [Buscas](/maratona/grafos/buscas/) |
| Componente fortemente conexa | O mesmo em grafo dirigido, respeitando o sentido. | [Componentes](/maratona/grafos/ordem-e-componentes/) |
| Corte | Separação dos vértices em dois lados; custa as arestas que cruzam. | [Fluxo](/maratona/grafos/fluxo/) |
| DAG | Grafo dirigido sem ciclo. | [Ordem](/maratona/grafos/ordem-e-componentes/) |
| Diâmetro | Maior distância entre dois vértices. | [Árvores](/maratona/grafos/arvores/) |
| Emparelhamento | Conjunto de arestas sem vértice em comum. | [Fluxo](/maratona/grafos/fluxo/) |
| Grafo funcional | Todo vértice tem exatamente uma saída. | [Sucessores](/maratona/grafos/ordem-e-componentes/) |
| Grau | Número de arestas do vértice; em grafo dirigido, de entrada e de saída. | [Buscas](/maratona/grafos/buscas/) |
| LCA | Lowest Common Ancestor: o ancestral comum mais fundo. | [Árvores](/maratona/grafos/arvores/) |
| Ponte | Aresta cuja remoção desconecta o grafo. | [Pontes](/maratona/grafos/ordem-e-componentes/) |
| Rede residual | O que ainda cabe em cada aresta, incluindo desfazer fluxo. | [Fluxo](/maratona/grafos/fluxo/) |
| Relaxar | Tentar melhorar a distância de v passando por u. | [Caminhos mínimos](/maratona/grafos/caminhos-minimos/) |

## Matemática e textos

| Termo | O que é | Onde aparece |
| --- | --- | --- |
| Borda | Trecho que é começo e fim do texto ao mesmo tempo. | [KMP](/maratona/strings/busca-de-padrao/) |
| Convolução | c[k] = soma de a[i] · b[j] com i + j = k. | [Polinômios](/maratona/matematica/polinomios/) |
| Coprimos | Números com MDC igual a 1. | [Números](/maratona/matematica/numeros/) |
| Crivo | Marcar os múltiplos de cada primo. | [Números](/maratona/matematica/numeros/) |
| Grundy | Número que resume uma posição de jogo; 0 é derrota. | [Jogos](/maratona/matematica/jogos/) |
| Inversão | Par fora de ordem: i < j com v[i] > v[j]. | [Divisão e conquista](/maratona/tecnicas/divisao-e-conquista/) |
| Inverso modular | Número que multiplicado por a dá 1 módulo M. | [Números](/maratona/matematica/numeros/) |
| LCP | Longest Common Prefix: tamanho do maior começo em comum. | [Sufixos](/maratona/strings/sufixos/) |
| LCS | Longest Common Subsequence: maior subsequência comum. | [Sequências](/maratona/pd/sequencias/) |
| Lexicográfica | Ordem de dicionário. | [Sufixos](/maratona/strings/sufixos/) |
| LIS | Longest Increasing Subsequence: maior subsequência crescente. | [Sequências](/maratona/pd/sequencias/) |
| mex | Menor inteiro ≥ 0 que não aparece no conjunto. | [Jogos](/maratona/matematica/jogos/) |
| Permutação | Uma ordem dos elementos, cada um uma vez. | [Contagem](/maratona/matematica/contagem/) |
| Subsequência | Elementos na ordem original, com ou sem buracos. | [Sequências](/maratona/pd/sequencias/) |
| Substring ou subvetor | Trecho contíguo, sem buracos. | [Prefixos](/maratona/tecnicas/prefixos/) |
