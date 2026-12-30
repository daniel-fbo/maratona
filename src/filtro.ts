// Busca por palavras nas tabelas: sem acento, com sinônimos e tolerante.
const SINONIMOS = [
  ["maior", "maxim"],
  ["menor", "minim"],
  ["trecho", "intervalo", "subvetor", "subarray", "faixa"],
  ["texto", "string", "palavra", "substring"],
  ["caminho", "rota", "distancia"],
  ["grupo", "componente"],
  ["quantos", "quantas", "contar", "numero"],
  ["jogo", "jogador"],
  ["ordenar", "ordem", "sort"],
  ["alterar", "alteracoes", "update"],
];

export const simples = (texto: string) =>
  texto
    .toLowerCase()
    .normalize("NFD")
    .replace(/\p{Diacritic}/gu, "");

/** Formas aceitas de um termo: ele, sem o plural, e os sinônimos. */
function formas(termo: string) {
  const raiz = termo.length > 4 ? termo.replace(/(?:o|a|os|as|s)$/, "") : termo;
  const grupo = SINONIMOS.find((g) => g.some((s) => s.startsWith(raiz)));
  return [raiz, ...(raiz.length > 3 ? (grupo ?? []) : [])];
}

/** Quais textos (já simplificados) batem; se nenhum tem tudo, os que têm mais. */
export function filtra(textos: string[], busca: string) {
  const termos = simples(busca).split(/\s+/).filter(Boolean).map(formas);
  const pontos = textos.map(
    (t) => termos.filter((f) => f.some((s) => t.includes(s))).length,
  );
  const melhor = Math.max(0, ...pontos);
  return {
    passa: pontos.map((p) => p === melhor && (p > 0 || !termos.length)),
    completo: melhor === termos.length,
    vazio: !termos.length,
  };
}
