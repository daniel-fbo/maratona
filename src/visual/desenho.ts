// Peças em SVG das visualizações. As cores vêm de src/estilos/tema.css.
export type Estado = "" | "ativo" | "feito" | "fora";
export type Quadro = { svg: string; texto: string };

export const L = 44;
const esc = (t: unknown) =>
  String(t).replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;");

export const tela = (w: number, h: number, corpo: string) =>
  `<svg viewBox="0 0 ${w} ${h}" width="${w}" style="min-width:${Math.round(w * 0.78)}px" aria-hidden="true">${corpo}</svg>`;

export const texto = (x: number, y: number, t: unknown, classe = "") =>
  `<text x="${x}" y="${y}" class="${classe}">${esc(t)}</text>`;

export const caixa = (
  x: number,
  y: number,
  w: number,
  h: number,
  t: unknown,
  estado: Estado = "",
) =>
  `<g class="v-${estado || "base"}"><rect x="${x}" y="${y}" width="${w}" height="${h}" rx="4"/>${texto(x + w / 2, y + h / 2, t)}</g>`;

export const linha = (
  x1: number,
  y1: number,
  x2: number,
  y2: number,
  estado: Estado = "",
  seta = false,
) => {
  let ponta = "";
  if (seta) {
    const a = Math.atan2(y2 - y1, x2 - x1);
    const p = (d: number) =>
      `${(x2 - 9 * Math.cos(a + d)).toFixed(1)} ${(y2 - 9 * Math.sin(a + d)).toFixed(1)}`;
    ponta = `<path class="v-ponta" d="M${p(0.45)}L${x2.toFixed(1)} ${y2.toFixed(1)}L${p(-0.45)}Z"/>`;
  }
  return `<g class="v-linha v-${estado || "base"}"><path d="M${x1.toFixed(1)} ${y1.toFixed(1)}L${x2.toFixed(1)} ${y2.toFixed(1)}"/>${ponta}</g>`;
};

/** Vetor com índices em cima e marcas (`lo`, `r`...) embaixo. */
export function vetor(
  valores: unknown[],
  {
    x = 0,
    y = 0,
    estado = () => "",
    marcas = {},
    indices = true,
    rotulo = "",
    desde = 0,
  }: {
    x?: number;
    y?: number;
    estado?: (i: number) => Estado;
    marcas?: Record<string, number>;
    indices?: boolean;
    rotulo?: string;
    desde?: number;
  } = {},
) {
  let s = rotulo ? texto(x - 10, y + 20 + L / 2, rotulo, "v-rotulo") : "";
  valores.forEach((v, i) => {
    if (indices) s += texto(x + i * L + L / 2, y + 10, i + desde, "v-indice");
    s += caixa(x + i * L + 1, y + 20, L - 2, L - 2, v, estado(i));
  });
  const nas: Record<number, string[]> = {};
  for (const [nome, i] of Object.entries(marcas)) (nas[i] ??= []).push(nome);
  for (const [i, nomes] of Object.entries(nas))
    s += texto(
      x + (Number(i) + 0.5) * L,
      y + 20 + L + 14,
      nomes.join(" "),
      "v-marca",
    );
  return s;
}

/** `acima` põe o texto extra em cima do vértice, longe das arestas. */
export type No = { x: number; y: number; nome?: unknown; acima?: boolean };
/** Grafo com posições fixas; `sob` é o texto embaixo de cada vértice. */
export function grafo(
  nos: No[],
  arestas: { de: number; para: number; peso?: unknown; estado?: Estado }[],
  {
    dirigido = false,
    estado = () => "",
    sob = () => "",
    raio = 19,
  }: {
    dirigido?: boolean;
    estado?: (i: number) => Estado;
    sob?: (i: number) => unknown;
    raio?: number;
  } = {},
) {
  let s = "";
  for (const { de, para, peso, estado: e } of arestas) {
    const [a, b] = [nos[de], nos[para]];
    const d = Math.hypot(b.x - a.x, b.y - a.y);
    const [ux, uy] = [(b.x - a.x) / d, (b.y - a.y) / d];
    s += linha(
      a.x + ux * raio,
      a.y + uy * raio,
      b.x - ux * (raio + (dirigido ? 2 : 0)),
      b.y - uy * (raio + (dirigido ? 2 : 0)),
      e,
      dirigido,
    );
    if (peso !== undefined)
      s += texto(
        (a.x + b.x) / 2 - uy * 13,
        (a.y + b.y) / 2 + ux * 13,
        peso,
        "v-peso",
      );
  }
  nos.forEach((n, i) => {
    s += `<g class="v-${estado(i) || "base"}"><circle cx="${n.x}" cy="${n.y}" r="${raio}"/>${texto(n.x, n.y, n.nome ?? i)}</g>`;
    const t = sob(i);
    if (t !== "")
      s += texto(n.x, n.y + (n.acima ? -raio - 12 : raio + 13), t, "v-marca");
  });
  return s;
}

/** Tabela com cabeçalhos de linha e coluna. */
export function tabela(
  linhas: unknown[],
  colunas: unknown[],
  valor: (i: number, j: number) => unknown,
  estado: (i: number, j: number) => Estado,
  { lado = 56, celula = 34 }: { lado?: number; celula?: number } = {},
) {
  let s = "";
  colunas.forEach((c, j) => {
    s += texto(lado + (j + 0.5) * celula, 12, c, "v-indice");
  });
  linhas.forEach((l, i) => {
    s += texto(lado - 8, 24 + (i + 0.5) * celula, l, "v-rotulo");
    colunas.forEach((_, j) => {
      s += caixa(
        lado + j * celula + 1,
        24 + i * celula + 1,
        celula - 2,
        celula - 2,
        valor(i, j),
        estado(i, j),
      );
    });
  });
  return tela(lado + colunas.length * celula, 26 + linhas.length * celula, s);
}

/** Posições de uma árvore binária completa guardada em vetor (raiz em 0). */
export const arvoreCompleta = (n: number, largura: number, passo = 62): No[] =>
  Array.from({ length: n }, (_, i) => {
    const nivel = Math.floor(Math.log2(i + 1));
    const pos = i + 1 - 2 ** nivel;
    return {
      x: ((pos + 0.5) * largura) / 2 ** nivel,
      y: 24 + nivel * passo,
    };
  });
