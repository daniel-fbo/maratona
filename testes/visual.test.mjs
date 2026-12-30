// Os quadros vêm do algoritmo rodando; aqui se confere o desenho e o resultado.
import assert from "node:assert/strict";
import { test } from "node:test";
import { visuais } from "../src/visual/passos.ts";

const quadros = Object.fromEntries(
  Object.entries(visuais).map(([nome, f]) => [nome, f()]),
);

for (const [nome, lista] of Object.entries(quadros))
  test(`${nome}: quadros completos e dentro da tela`, () => {
    assert.ok(lista.length > 1);
    for (const { svg, texto } of lista) {
      assert.ok(texto.length > 10 && texto.length < 260, texto);
      assert.doesNotMatch(svg + texto, /NaN|undefined|null|Infinity/);
      const [, w, h] = /viewBox="0 0 (\S+) (\S+)"/.exec(svg).map(Number);
      for (const [, x, y] of svg.matchAll(/<text x="(\S+)" y="(\S+)"/g))
        assert.ok(
          +x >= 0 && +x <= w && +y >= 0 && +y <= h,
          `${x},${y} em ${w}x${h}`,
        );
      for (const [, x, y, l, a] of svg.matchAll(
        /<rect[^>]* x="(\S+)" y="(\S+)" width="(\S+)" height="(\S+)"/g,
      ))
        assert.ok(+x >= 0 && +y >= 0 && +x + +l <= w && +y + +a <= h);
      for (const [, x, y, r] of svg.matchAll(
        /cx="(\S+)" cy="(\S+)" r="(\S+)"/g,
      ))
        assert.ok(
          x - r >= 0 && y - r >= 0 && +x + +r <= w && +y + +r <= h,
          `${x},${y}`,
        );
    }
  });

const fim = {
  "busca-binaria": /v\[6\] = 14/,
  janela: /melhor tamanho 4/,
  dijkstra: /caminhos mínimos/,
  kruskal: /custo 12/,
  mochila: /Resposta 12/,
  edicao: /Distância 2/,
  lis: /Tamanho 4/,
  kmp: /π\[6\] = 3/,
  intervalos: /Já são 3/,
  "corte-minimo": /= 9, igual ao fluxo/,
};
for (const [nome, esperado] of Object.entries(fim))
  test(`${nome}: chega ao resultado certo`, () =>
    assert.match(quadros[nome].at(-1).texto, esperado));
