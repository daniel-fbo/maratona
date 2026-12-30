// Conta operações por complexidade, para dizer o que passa no tempo.
export const POR_SEGUNDO = 1e8;

const log = (n: number) => Math.max(1, Math.log2(n));
/** Do mais caro para o mais barato. */
export const complexidades: { nome: string; conta: (n: number) => number }[] = [
  {
    nome: "O(n!)",
    conta: (n) => {
      let r = 1;
      for (let i = 2; i <= n && r < 1e30; i++) r *= i;
      return r;
    },
  },
  { nome: "O(2ⁿ · n)", conta: (n) => 2 ** Math.min(n, 1000) * n },
  { nome: "O(2ⁿ)", conta: (n) => 2 ** Math.min(n, 1000) },
  { nome: "O(n⁴)", conta: (n) => n ** 4 },
  { nome: "O(n³)", conta: (n) => n ** 3 },
  { nome: "O(n² log n)", conta: (n) => n ** 2 * log(n) },
  { nome: "O(n²)", conta: (n) => n ** 2 },
  { nome: "O(n √n)", conta: (n) => n * Math.sqrt(n) },
  { nome: "O(n log² n)", conta: (n) => n * log(n) ** 2 },
  { nome: "O(n log n)", conta: (n) => n * log(n) },
  { nome: "O(n)", conta: (n) => n },
  { nome: "O(√n)", conta: (n) => Math.sqrt(n) },
  { nome: "O(log n)", conta: (n) => log(n) },
];

export type Veredito = "passa" | "no limite" | "estoura";
/** Até 1x o orçamento passa; até 10x depende da constante. */
export function veredito(operacoes: number, segundos: number): Veredito {
  const orcamento = segundos * POR_SEGUNDO;
  if (operacoes <= orcamento) return "passa";
  return operacoes <= 10 * orcamento ? "no limite" : "estoura";
}

/** Lê `2e5`, `200000`, `10^5`, `2*10^5` e `200 000`. */
export function lerNumero(texto: string): number {
  const limpo = texto.replace(/[\s_.]/g, "").replace(",", ".");
  const m = /^(?:(\d+(?:\.\d+)?)[*x·])?10\^(\d+)$/i.exec(limpo);
  if (m) return Number(m[1] ?? 1) * 10 ** Number(m[2]);
  return limpo ? Number(limpo) : NaN;
}
