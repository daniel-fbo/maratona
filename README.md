# Maratona

Consulta de programação competitiva para usar enquanto se resolve questão: do enunciado para a técnica, do limite para a complexidade, e o código testado.

**No ar:** https://daniel-fbo.github.io/maratona/

## Como funciona

Site estático em [Astro](https://astro.build) + [Starlight](https://starlight.astro.build), publicado no GitHub Pages a cada push na `main`.

- `src/content/docs/<categoria>/<assunto>.md`: as páginas. A ordem do menu fica em `src/categorias.mjs`.
- `codigo/<categoria>/<nome>.cpp`: cada código, com ficha no topo, o trecho mostrado entre `// >>>` e `// <<<` e o teste embaixo.
- `src/visual/passos.ts`: as visualizações. Cada uma roda o algoritmo no build e guarda um quadro por passo.
- `src/regras.mjs`: o que é conferido em todo deploy.

Nas páginas, estas marcas ficam sozinhas na linha, com uma linha em branco antes e depois:

| Marca                             | Vira                                               |
| --------------------------------- | -------------------------------------------------- |
| `<codigo id="grafos/dijkstra" />` | Ficha e código; `fechado` deixa atrás de um clique |
| `<visual nome="dijkstra" />`      | Passo a passo                                      |
| `<treino cses="1671 1195" />`     | Links para questões do CSES                        |
| `<calculadora />`, `<filtro />`   | Calculadora de limites; filtro das tabelas         |

## Comandos

| Comando                            | O que faz                                              |
| ---------------------------------- | ------------------------------------------------------ |
| `npm run dev`                      | Servidor local (a busca só funciona no build)          |
| `npm run codigos`                  | Compila e testa os códigos que mudaram, com sanitizers |
| `npm run codigos -- dijkstra`      | Só os que têm o termo no caminho                       |
| `npm run mapa`                     | Páginas e os códigos de cada uma                       |
| `npm run mapa -- --busca dijkstra` | Onde um termo aparece                                  |
| `npm run validar`                  | Confere marcas, links, tabelas e fichas                |
| `npm run verificar`                | Validação, testes, códigos, formatação, tipos e build  |

Os testes dos códigos pedem `g++` com C++17 e `gcc`.
