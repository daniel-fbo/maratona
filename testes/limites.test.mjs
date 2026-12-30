import assert from "node:assert/strict";
import { test } from "node:test";
import { complexidades, lerNumero, veredito } from "../src/limites.ts";

test("lê n nos formatos de enunciado", () => {
  for (const t of ["200000", "2e5", "2*10^5", "200 000", "200.000", "200_000"])
    assert.equal(lerNumero(t), 200000, t);
  assert.equal(lerNumero("10^9"), 1e9);
  for (const t of ["", "abc", "10^"]) assert.ok(Number.isNaN(lerNumero(t)), t);
});

const passa = (n, s = 1) =>
  complexidades
    .filter((c) => veredito(c.conta(n), s) === "passa")
    .map((c) => c.nome);

test("a calculadora concorda com a tabela de bolso", () => {
  assert.ok(passa(10).includes("O(n!)"));
  assert.ok(!passa(13).includes("O(n!)"));
  assert.ok(passa(20).includes("O(2ⁿ · n)"));
  assert.ok(passa(400).includes("O(n³)"));
  assert.ok(passa(5000).includes("O(n²)"));
  assert.ok(passa(2e5).includes("O(n log n)") && !passa(2e5).includes("O(n²)"));
  assert.ok(passa(1e8).includes("O(n)") && !passa(1e8).includes("O(n log n)"));
  assert.ok(passa(1e16).includes("O(√n)"));
  assert.deepEqual(passa(1e18), ["O(log n)"]);
});
