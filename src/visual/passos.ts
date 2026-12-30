// Visualizações: cada função roda o algoritmo e devolve um quadro por passo.
import {
  type Estado,
  L,
  type No,
  type Quadro,
  arvoreCompleta,
  caixa,
  grafo,
  linha,
  tabela,
  tela,
  texto,
  vetor,
} from "./desenho.ts";

const INF = Infinity;
const mostra = (d: number) => (d === INF ? "∞" : d);

function buscaBinaria(): Quadro[] {
  const v = [1, 3, 4, 7, 9, 11, 14, 18, 21, 25];
  const x = 14;
  const quadros: Quadro[] = [];
  let [lo, hi] = [0, v.length];
  const desenha = (m: number, t: string) =>
    quadros.push({
      svg: tela(
        (v.length + 1) * L,
        94,
        vetor([...v, "fim"], {
          estado: (i) =>
            i === m ? "ativo" : i < lo ? "fora" : i >= hi ? "feito" : "",
          marcas: m < 0 ? { lo, hi } : { lo, m, hi },
        }),
      ),
      texto: t,
    });
  desenha(-1, `Primeiro valor ≥ ${x}. A resposta está em [lo, hi].`);
  while (lo < hi) {
    const m = (lo + hi) >> 1;
    const serve = v[m] >= x;
    desenha(
      m,
      serve
        ? `v[${m}] = ${v[m]} ≥ ${x}: serve. A resposta é ${m} ou antes: hi = ${m}.`
        : `v[${m}] = ${v[m]} < ${x}: não serve, nem nada antes dele: lo = ${m + 1}.`,
    );
    if (serve) hi = m;
    else lo = m + 1;
  }
  desenha(-1, `lo = hi = ${lo}: a resposta é v[${lo}] = ${v[lo]}.`);
  return quadros;
}

function janela(): Quadro[] {
  const v = [2, 1, 5, 1, 3, 2, 1, 1];
  const S = 7;
  const quadros: Quadro[] = [];
  let [l, soma, melhor] = [0, 0, 0];
  const desenha = (r: number, t: string) =>
    quadros.push({
      svg: tela(
        v.length * L,
        94,
        vetor(v, {
          estado: (i) => (i >= l && i <= r ? "ativo" : i < l ? "fora" : ""),
          marcas: { l, r },
        }),
      ),
      texto: `${t} Soma ${soma}, melhor tamanho ${melhor}.`,
    });
  for (let r = 0; r < v.length; r++) {
    soma += v[r];
    const saiu = [];
    while (soma > S) {
      saiu.push(v[l]);
      soma -= v[l++];
    }
    melhor = Math.max(melhor, r - l + 1);
    desenha(
      r,
      saiu.length
        ? `Entra ${v[r]} e passa de ${S}: ${saiu.length > 1 ? "saem" : "sai"} ${saiu.join(", ")} pela esquerda.`
        : `Entra ${v[r]} e ainda cabe em ${S}.`,
    );
  }
  return quadros;
}

function prefixo2d(): Quadro[] {
  const [R, C, r1, r2, c1, c2] = [5, 7, 2, 3, 2, 5];
  const base = (f: (i: number, j: number) => Estado, t: string): Quadro => ({
    svg: tabela(
      Array.from({ length: R }, (_, i) => i),
      Array.from({ length: C }, (_, j) => j),
      () => "",
      f,
    ),
    texto: t,
  });
  const alvo = (i: number, j: number) =>
    i >= r1 && i <= r2 && j >= c1 && j <= c2;
  const marca =
    (li: number, lj: number) =>
    (i: number, j: number): Estado =>
      alvo(i, j) ? "ativo" : i < li && j < lj ? "feito" : "";
  return [
    base(
      marca(0, 0),
      "Queremos a soma do retângulo em destaque: linhas 2 a 3, colunas 2 a 5.",
    ),
    base(
      marca(r2 + 1, c2 + 1),
      "Comece por P[4][6]: tudo de (0, 0) até o canto. Sobra o que está em volta.",
    ),
    base(marca(r1, c2 + 1), "Tire P[2][6]: as linhas acima do retângulo."),
    base(marca(r2 + 1, c1), "Tire P[4][2]: as colunas à esquerda."),
    base(marca(r1, c1), "Este canto saiu duas vezes: some P[2][2] de volta."),
  ];
}

function pilhaMonotonica(): Quadro[] {
  const v = [4, 2, 1, 3, 6, 5];
  const resp: unknown[] = v.map(() => "");
  const pilha: number[] = [];
  const quadros: Quadro[] = [];
  const desenha = (i: number, t: string) =>
    quadros.push({
      svg: tela(
        110 + v.length * L,
        200,
        vetor(v, {
          x: 100,
          rotulo: "v",
          estado: (j) =>
            j === i
              ? "ativo"
              : pilha.includes(j)
                ? "feito"
                : j < i
                  ? "fora"
                  : "",
        }) +
          vetor(resp, { x: 100, y: 60, indices: false, rotulo: "próximo" }) +
          vetor(pilha.length ? pilha.map((j) => v[j]) : ["vazia"], {
            x: 100,
            y: 122,
            indices: false,
            rotulo: "pilha",
          }),
      ),
      texto: t,
    });
  v.forEach((x, i) => {
    const saem: number[] = [];
    while (pilha.length && v[pilha.at(-1)!] < x) {
      const j = pilha.pop()!;
      resp[j] = x;
      saem.push(v[j]);
    }
    pilha.push(i);
    desenha(
      i,
      saem.length
        ? `${x} é o próximo maior de ${saem.join(", ")}: ${saem.length > 1 ? "saem" : "sai"} da pilha. Depois ${x} entra.`
        : `${x} não passa do topo: só entra na pilha, à espera de alguém maior.`,
    );
  });
  desenha(
    -1,
    "Quem sobrou na pilha não tem próximo maior. Cada um entrou e saiu no máximo uma vez: O(n).",
  );
  return quadros;
}

function mergeSort(): Quadro[] {
  const v = [5, 2, 8, 1, 9, 3, 7, 4];
  const quadros: Quadro[] = [];
  const desenha = (tam: number, t: string) => {
    let s = "";
    for (let i = 0; i < v.length; i += tam)
      s += vetor(v.slice(i, i + tam), {
        x: i * L + (i / tam) * 14,
        indices: false,
        y: -14,
        estado: () => ((i / tam) % 2 ? "feito" : ""),
      });
    quadros.push({
      svg: tela(v.length * L + (v.length / tam - 1) * 14, 56, s),
      texto: t,
    });
  };
  desenha(1, "Blocos de 1 já estão ordenados.");
  for (let tam = 1; tam < v.length; tam *= 2) {
    for (let i = 0; i < v.length; i += 2 * tam)
      v.splice(i, 2 * tam, ...v.slice(i, i + 2 * tam).sort((a, b) => a - b));
    desenha(
      2 * tam,
      2 * tam < v.length
        ? `Intercala de dois em dois: blocos de ${2 * tam}. Custo n no nível inteiro.`
        : "log₂ 8 = 3 níveis, n por nível: O(n log n).",
    );
  }
  return quadros;
}

function heap(): Quadro[] {
  const h = [1, 4, 3, 9, 6, 7];
  const quadros: Quadro[] = [];
  const W = 400;
  const desenha = (ativos: number[], t: string) => {
    const nos = arvoreCompleta(h.length, W).map((n, i) => ({
      ...n,
      nome: h[i],
    }));
    quadros.push({
      svg: tela(
        W,
        270,
        grafo(
          nos,
          h.slice(1).map((_, i) => ({ de: i >> 1, para: i + 1 })),
          { estado: (i) => (ativos.includes(i) ? "ativo" : "") },
        ) +
          vetor(h, {
            y: 192,
            x: (W - h.length * L) / 2,
            estado: (i) => (ativos.includes(i) ? "ativo" : ""),
          }),
      ),
      texto: t,
    });
  };
  desenha(
    [],
    "Heap de mínimo: todo pai ≤ filhos. No vetor, os filhos de i são 2i+1 e 2i+2.",
  );
  h.push(2);
  let i = h.length - 1;
  desenha([i], "Inserir 2: entra na primeira vaga, no fim do vetor.");
  while (i > 0 && h[i] < h[(i - 1) >> 1]) {
    const p = (i - 1) >> 1;
    const pai = h[p];
    [h[i], h[p]] = [h[p], h[i]];
    i = p;
    desenha([i], `2 < ${pai}: troca com o pai e sobe.`);
  }
  desenha([], `2 ≥ ${h[0]}: parou. Subiu no máximo a altura, O(log n).`);
  return quadros;
}

function unionFind(): Quadro[] {
  const n = 7;
  const p = Array.from({ length: n }, (_, i) => i);
  const tam = Array(n).fill(1);
  const quadros: Quadro[] = [];
  const raiz = (x: number): number => (p[x] === x ? x : raiz(p[x]));
  const desenha = (ativos: number[], t: string) => {
    const filhos = p.map((_, i) =>
      p.flatMap((q, j) => (q === i && j !== i ? [j] : [])),
    );
    const largura = (x: number): number =>
      Math.max(
        1,
        filhos[x].reduce((s, f) => s + largura(f), 0),
      );
    const nos: No[] = Array(n);
    const poe = (x: number, esq: number, nivel: number) => {
      nos[x] = { x: (esq + largura(x) / 2) * 60, y: 24 + nivel * 58 };
      for (const f of filhos[x]) {
        poe(f, esq, nivel + 1);
        esq += largura(f);
      }
    };
    let esq = 0;
    for (let r = 0; r < n; r++)
      if (p[r] === r) {
        poe(r, esq, 0);
        esq += largura(r);
      }
    quadros.push({
      svg: tela(
        n * 60,
        200,
        grafo(
          nos,
          p.flatMap((q, i) => (q !== i ? [{ de: i, para: q }] : [])),
          {
            dirigido: true,
            estado: (i) => (ativos.includes(i) ? "ativo" : ""),
          },
        ),
      ),
      texto: t,
    });
  };
  desenha(
    [],
    "Cada um é o próprio grupo. A seta aponta para o pai; a raiz representa o grupo.",
  );
  for (const [a, b] of [
    [0, 1],
    [2, 3],
    [0, 2],
    [4, 5],
    [4, 0],
  ]) {
    let [x, y] = [raiz(a), raiz(b)];
    if (tam[x] < tam[y]) [x, y] = [y, x];
    p[y] = x;
    tam[x] += tam[y];
    desenha(
      [x, y],
      `une(${a}, ${b}): a raiz ${y} (grupo menor) passa a apontar para ${x}.`,
    );
  }
  p[3] = raiz(3);
  desenha(
    [3, raiz(3)],
    "find(3) comprime o caminho: 3 passa a apontar direto para a raiz.",
  );
  return quadros;
}

function segmentTree(): Quadro[] {
  const v = [5, 3, 8, 6, 2, 7, 4, 1];
  const n = v.length;
  const W = 460;
  const t = Array(2 * n).fill(0);
  for (let i = 0; i < n; i++) t[n + i] = v[i];
  for (let i = n - 1; i > 0; i--) t[i] = t[2 * i] + t[2 * i + 1];
  const quadros: Quadro[] = [];
  const desenha = (ativos: number[], feitos: number[], legenda: string) =>
    quadros.push({
      svg: tela(
        W,
        250,
        grafo(
          arvoreCompleta(2 * n - 1, W).map((p, i) => ({
            ...p,
            nome: t[i + 1],
          })),
          Array.from({ length: 2 * n - 2 }, (_, i) => ({
            de: i >> 1,
            para: i + 1,
          })),
          {
            estado: (i) =>
              ativos.includes(i + 1)
                ? "ativo"
                : feitos.includes(i + 1)
                  ? "feito"
                  : "",
            sob: (i) => (i + 1 >= n ? i + 1 - n : ""),
          },
        ),
      ),
      texto: legenda,
    });
  desenha([], [], "Folhas são o vetor; cada nó guarda a soma dos dois filhos.");
  const usados: number[] = [];
  let soma = 0;
  for (let [l, r] = [1 + n, 7 + n]; l < r; l >>= 1, r >>= 1) {
    if (l & 1) {
      usados.push(l);
      soma += t[l++];
    }
    if (r & 1) {
      usados.push(--r);
      soma += t[r];
    }
  }
  desenha(
    usados,
    [],
    `Soma de [1, 6]: bastam ${usados.length} nós, ${usados.map((u) => t[u]).join(" + ")} = ${soma}.`,
  );
  const caminho = [4 + n];
  t[4 + n] = 9;
  for (let i = (4 + n) >> 1; i; i >>= 1) {
    t[i] = t[2 * i] + t[2 * i + 1];
    caminho.push(i);
  }
  desenha(
    [caminho[0]],
    caminho.slice(1),
    "v[4] = 9: só os nós do caminho até a raiz são refeitos, O(log n).",
  );
  return quadros;
}

function fenwick(): Quadro[] {
  const n = 8;
  const lsb = (i: number) => i & -i;
  const quadro = (ativos: number[], t: string): Quadro => {
    let s = "";
    for (let i = 1; i <= n; i++) {
      const nivel = Math.log2(lsb(i));
      s += caixa(
        (i - lsb(i)) * L + 1,
        8 + (3 - nivel) * 38,
        lsb(i) * L - 2,
        32,
        `t[${i}]`,
        ativos.includes(i) ? "ativo" : "",
      );
      s += texto((i - 0.5) * L, 172, i, "v-indice");
    }
    return { svg: tela(n * L, 184, s), texto: t };
  };
  const soma = [];
  for (let i = 7; i > 0; i -= lsb(i)) soma.push(i);
  const add = [];
  for (let i = 5; i <= n; i += lsb(i)) add.push(i);
  return [
    quadro(
      [],
      "t[i] guarda a soma das posições embaixo da barra: um bloco de tamanho i & -i que termina em i.",
    ),
    quadro(
      soma,
      `sum(7): ${soma.map((i) => `t[${i}]`).join(" + ")}. A cada passo, i -= i & -i.`,
    ),
    quadro(
      add,
      `add(5, x): toda barra que cobre a posição 5 muda: ${add.map((i) => `t[${i}]`).join(", ")}. A cada passo, i += i & -i.`,
    ),
  ];
}

function bfsGrade(): Quadro[] {
  const g = ["S..#....", ".#.#.##.", ".#...#..", "...#...#"];
  const [R, C, q] = [g.length, g[0].length, 40];
  const d: number[][] = g.map((l) => [...l].map((c) => (c === "S" ? 0 : -1)));
  let camada = [[0, 0]];
  const quadros: Quadro[] = [];
  const desenha = (k: number, t: string) => {
    let s = "";
    for (let r = 0; r < R; r++)
      for (let c = 0; c < C; c++)
        s +=
          g[r][c] === "#"
            ? `<rect class="v-parede" x="${c * q + 1}" y="${r * q + 1}" width="${q - 2}" height="${q - 2}" rx="4"/>`
            : caixa(
                c * q + 1,
                r * q + 1,
                q - 2,
                q - 2,
                d[r][c] < 0 ? "" : d[r][c],
                d[r][c] === k ? "ativo" : d[r][c] >= 0 ? "feito" : "",
              );
    quadros.push({ svg: tela(C * q, R * q, s), texto: t });
  };
  desenha(0, "A origem entra na fila com distância 0.");
  for (let k = 1; ; k++) {
    const prox: number[][] = [];
    for (const [r, c] of camada)
      for (const [x, y] of [
        [r - 1, c],
        [r + 1, c],
        [r, c - 1],
        [r, c + 1],
      ])
        if (g[x]?.[y] && g[x][y] !== "#" && d[x][y] < 0) {
          d[x][y] = k;
          prox.push([x, y]);
        }
    if (!prox.length) break;
    camada = prox;
    desenha(
      k,
      `Camada ${k}: vizinhos ainda não vistos da camada ${k - 1}. A primeira visita já é a menor distância.`,
    );
  }
  return quadros;
}

const cidade: No[] = [
  { x: 40, y: 110, nome: "A" },
  { x: 160, y: 40, nome: "B", acima: true },
  { x: 160, y: 180, nome: "C" },
  { x: 300, y: 40, nome: "D", acima: true },
  { x: 300, y: 180, nome: "E" },
  { x: 420, y: 110, nome: "F" },
];
const ruas = [
  [0, 1, 4],
  [0, 2, 1],
  [2, 1, 2],
  [1, 3, 5],
  [2, 4, 8],
  [3, 4, 1],
  [3, 5, 6],
  [4, 5, 3],
];

function dijkstra(): Quadro[] {
  const d = cidade.map((_, i) => (i ? INF : 0));
  const pai = cidade.map(() => -1);
  const fixo = cidade.map(() => false);
  const quadros: Quadro[] = [];
  const nome = (i: number) => cidade[i].nome;
  const desenha = (u: number, t: string) =>
    quadros.push({
      svg: tela(
        460,
        230,
        grafo(
          cidade,
          ruas.map(([de, para, peso]) => ({
            de,
            para,
            peso,
            estado: de === u ? "ativo" : pai[para] === de ? "feito" : "",
          })),
          {
            dirigido: true,
            estado: (i) => (i === u ? "ativo" : fixo[i] ? "feito" : ""),
            sob: (i) => mostra(d[i]),
          },
        ),
      ),
      texto: t,
    });
  desenha(
    -1,
    "Embaixo de cada vértice, a menor distância conhecida. Só a origem começa com 0.",
  );
  for (;;) {
    let u = -1;
    d.forEach((x, i) => {
      if (!fixo[i] && x < INF && (u < 0 || x < d[u])) u = i;
    });
    if (u < 0) break;
    fixo[u] = true;
    const melhora: string[] = [];
    for (const [a, v, w] of ruas)
      if (a === u && d[u] + w < d[v]) {
        d[v] = d[u] + w;
        pai[v] = u;
        melhora.push(`${nome(v)} = ${d[v]}`);
      }
    desenha(
      u,
      `Sai ${nome(u)}, o mais perto (${d[u]}): distância definitiva. ${melhora.length ? `Melhora ${melhora.join(" e ")}.` : "Nada melhora."}`,
    );
  }
  desenha(-1, "Fim. As arestas marcadas formam a árvore de caminhos mínimos.");
  return quadros;
}

function kahn(): Quadro[] {
  const nos: No[] = [
    { x: 40, y: 40, nome: "A" },
    { x: 40, y: 150, nome: "B" },
    { x: 170, y: 40, nome: "C" },
    { x: 170, y: 150, nome: "D" },
    { x: 300, y: 95, nome: "E" },
    { x: 420, y: 95, nome: "F" },
  ];
  const arestas = [
    [0, 2],
    [1, 2],
    [1, 3],
    [2, 4],
    [3, 4],
    [4, 5],
  ];
  const grau = nos.map((_, i) => arestas.filter(([, v]) => v === i).length);
  const ordem: number[] = [];
  const fila = grau.flatMap((g, i) => (g ? [] : [i]));
  const quadros: Quadro[] = [];
  const desenha = (u: number, t: string) =>
    quadros.push({
      svg: tela(
        460,
        200,
        grafo(
          nos,
          arestas.map(([de, para]) => ({
            de,
            para,
            estado: de === u ? "ativo" : ordem.includes(de) ? "fora" : "",
          })),
          {
            dirigido: true,
            estado: (i) =>
              i === u ? "ativo" : ordem.includes(i) ? "feito" : "",
            sob: (i) => (ordem.includes(i) ? "" : grau[i]),
          },
        ),
      ),
      texto: `${t} Ordem: ${ordem.map((i) => nos[i].nome).join(" ") || "vazia"}.`,
    });
  desenha(
    -1,
    "O número é quantas dependências faltam. A e B não têm nenhuma: entram na fila.",
  );
  while (fila.length) {
    const u = fila.shift()!;
    ordem.push(u);
    const livres = [];
    for (const [a, v] of arestas)
      if (a === u && --grau[v] === 0) {
        fila.push(v);
        livres.push(nos[v].nome);
      }
    desenha(
      u,
      `Sai ${nos[u].nome}.${livres.length ? ` ${livres.join(" e ")} chegou a 0: entra na fila.` : ""}`,
    );
  }
  return quadros;
}

function kruskal(): Quadro[] {
  const c = cidade.map((_, i) => i);
  const ordem = [...ruas].sort((a, b) => a[2] - b[2]);
  const estado = new Map<number[], Estado>();
  const quadros: Quadro[] = [];
  let total = 0;
  const desenha = (atual: number[] | null, t: string) =>
    quadros.push({
      svg: tela(
        460,
        220,
        grafo(
          cidade,
          ruas.map((r) => ({
            de: r[0],
            para: r[1],
            peso: r[2],
            estado: r === atual ? "ativo" : (estado.get(r) ?? ""),
          })),
          {
            estado: (i) =>
              c.filter((x) => x === c[i]).length > 1 ? "feito" : "",
          },
        ),
      ),
      texto: t,
    });
  desenha(null, "Ordene as arestas por peso e olhe uma de cada vez.");
  let usadas = 0;
  for (const r of ordem) {
    const [u, v, w] = r;
    const nome = `${[cidade[u].nome, cidade[v].nome].sort().join("")} (${w})`;
    if (c[u] === c[v]) {
      estado.set(r, "fora");
      desenha(
        r,
        `${nome} liga vértices que já estão juntos: fecharia um ciclo, descarta.`,
      );
      continue;
    }
    const velho = c[v];
    c.forEach((x, i) => {
      if (x === velho) c[i] = c[u];
    });
    total += w;
    estado.set(r, "feito");
    desenha(r, `${nome} junta dois grupos: entra. Total ${total}.`);
    if (++usadas === cidade.length - 1) break;
  }
  desenha(
    null,
    `n - 1 = ${cidade.length - 1} arestas: árvore pronta, custo ${total}.`,
  );
  return quadros;
}

function mochila(): Quadro[] {
  const itens = [
    { p: 2, v: 3 },
    { p: 3, v: 4 },
    { p: 4, v: 5 },
    { p: 5, v: 8 },
  ];
  const W = 8;
  const dp = [Array(W + 1).fill(0)];
  const nomes = ["nenhum", ...itens.map((i) => `+ p${i.p} v${i.v}`)];
  const quadros: Quadro[] = [];
  const desenha = (e: (i: number, j: number) => Estado, t: string) =>
    quadros.push({
      svg: tabela(
        nomes,
        Array.from({ length: W + 1 }, (_, w) => w),
        (i, w) => dp[i]?.[w] ?? "",
        e,
        { lado: 88 },
      ),
      texto: t,
    });
  desenha(
    (i) => (i === 0 ? "feito" : ""),
    "dp[i][w] = melhor valor com os i primeiros itens e capacidade w. Sem itens, tudo é 0.",
  );
  itens.forEach(({ p, v }, k) => {
    const ant = dp[k];
    dp.push(ant.map((x, w) => (w >= p ? Math.max(x, ant[w - p] + v) : x)));
    const mudou = dp[k + 1].map((x, w) => x !== ant[w]);
    desenha(
      (i, w) =>
        i === k + 1 ? (mudou[w] ? "ativo" : "") : i <= k ? "feito" : "",
      `Item de peso ${p} e valor ${v}: não pegar repete a linha de cima; pegar olha ${p} colunas à esquerda e soma ${v}. Em destaque, onde pegar ganhou.`,
    );
  });
  const pegos: [number, number][] = [];
  for (let i = itens.length, w = W; i > 0; i--)
    if (dp[i][w] !== dp[i - 1][w]) {
      pegos.push([i, w]);
      w -= itens[i - 1].p;
    }
  desenha(
    (i, w) => (pegos.some(([a, b]) => a === i && b === w) ? "ativo" : "feito"),
    `Resposta ${dp.at(-1)![W]}. Voltando de baixo: onde o valor difere da linha de cima, o item foi pego.`,
  );
  return quadros;
}

function edicao(): Quadro[] {
  const [a, b] = ["carta", "corte"];
  const dp = Array.from({ length: a.length + 1 }, (_, i) =>
    Array.from({ length: b.length + 1 }, (_, j) => (i ? (j ? 0 : i) : j)),
  );
  const quadros: Quadro[] = [];
  const desenha = (
    ate: number,
    e: (i: number, j: number) => Estado,
    t: string,
  ) =>
    quadros.push({
      svg: tabela(
        ["vazia", ...a],
        ["", ...b],
        (i, j) => (i <= ate || j === 0 ? dp[i][j] : ""),
        e,
        { lado: 62 },
      ),
      texto: t,
    });
  desenha(
    0,
    (i, j) => (i && j ? "" : "feito"),
    "dp[i][j] = menor custo para transformar as i primeiras letras de “carta” nas j primeiras de “corte”. Contra a vazia, só lacunas.",
  );
  for (let i = 1; i <= a.length; i++) {
    for (let j = 1; j <= b.length; j++)
      dp[i][j] = Math.min(
        dp[i - 1][j - 1] + (a[i - 1] === b[j - 1] ? 0 : 1),
        dp[i - 1][j] + 1,
        dp[i][j - 1] + 1,
      );
    desenha(
      i,
      (x, j) =>
        x === i
          ? j && a[i - 1] === b[j - 1]
            ? "ativo"
            : ""
          : x < i || !j
            ? "feito"
            : "",
      `Linha “${a[i - 1]}”: mínimo entre a diagonal (trocar), cima (apagar) e esquerda (inserir). Letra igual, em destaque, copia a diagonal de graça.`,
    );
  }
  const caminho = new Set<string>();
  for (let [i, j] = [a.length, b.length]; i || j;) {
    caminho.add(`${i},${j}`);
    if (
      i &&
      j &&
      dp[i][j] === dp[i - 1][j - 1] + (a[i - 1] === b[j - 1] ? 0 : 1)
    ) {
      i--;
      j--;
    } else if (i && dp[i][j] === dp[i - 1][j] + 1) i--;
    else j--;
  }
  desenha(
    a.length,
    (i, j) => (caminho.has(`${i},${j}`) ? "ativo" : "feito"),
    `Distância ${dp[a.length][b.length]}. O caminho de volta mostra quais operações foram feitas.`,
  );
  return quadros;
}

function lis(): Quadro[] {
  const v = [3, 1, 4, 1, 5, 9, 2, 6];
  const cauda: number[] = [];
  const quadros: Quadro[] = [];
  const desenha = (i: number, k: number, t: string) =>
    quadros.push({
      svg: tela(
        80 + v.length * L,
        146,
        vetor(v, {
          x: 76,
          rotulo: "v",
          estado: (j) => (j === i ? "ativo" : j < i ? "fora" : ""),
        }) +
          vetor(cauda.length ? cauda : ["-"], {
            x: 76,
            y: 72,
            rotulo: "cauda",
            desde: 1,
            estado: (j) => (j === k ? "ativo" : ""),
          }),
      ),
      texto: t,
    });
  v.forEach((x, i) => {
    let k = cauda.findIndex((c) => c >= x);
    const velho = cauda[k];
    if (k < 0) k = cauda.push(x) - 1;
    else cauda[k] = x;
    desenha(
      i,
      k,
      velho === undefined
        ? `${x} é maior que todos os finais: a maior sequência agora tem ${k + 1}.`
        : velho === x
          ? `${x} já é o melhor final para o tamanho ${k + 1}: nada muda.`
          : `${x} entra no lugar de ${velho}: sequência de tamanho ${k + 1} com final menor, mais fácil de continuar.`,
    );
  });
  desenha(
    -1,
    -1,
    `Tamanho ${cauda.length}. Atenção: “cauda” não é a sequência, só os finais; para reconstruir, guarde os pais.`,
  );
  return quadros;
}

function kmp(): Quadro[] {
  const s = "aabaaab";
  const pi = Array(s.length).fill("");
  pi[0] = 0;
  const quadros: Quadro[] = [];
  const desenha = (i: number, k: number, t: string) =>
    quadros.push({
      svg: tela(
        50 + s.length * L,
        136,
        vetor([...s], {
          x: 44,
          rotulo: "s",
          estado: (j) =>
            j > i - k && j <= i
              ? "ativo"
              : j < k
                ? "feito"
                : j > i
                  ? "fora"
                  : "",
        }) + vetor(pi, { x: 44, y: 62, rotulo: "π", indices: false }),
      ),
      texto: t,
    });
  desenha(
    0,
    0,
    "π[i] = tamanho do maior começo de s que também é final de s[0..i]. π[0] = 0.",
  );
  for (let i = 1; i < s.length; i++) {
    let k = pi[i - 1];
    const caiu = [];
    while (k > 0 && s[i] !== s[k]) {
      caiu.push(k);
      k = pi[k - 1];
    }
    if (s[i] === s[k]) k++;
    pi[i] = k;
    desenha(
      i,
      k,
      `${caiu.length ? `Borda ${caiu.join(", depois ")} não estende com “${s[i]}”: tenta a borda da borda. ` : ""}π[${i}] = ${k}${k ? `: “${s.slice(0, k)}” está no começo e no fim (podem se sobrepor).` : ": nenhuma borda."}`,
    );
  }
  return quadros;
}

function intervalos(): Quadro[] {
  const iv = [
    [0, 6],
    [1, 4],
    [3, 5],
    [5, 7],
    [3, 9],
    [6, 10],
    [8, 11],
  ].sort((a, b) => a[1] - b[1]);
  const u = 38;
  const quadros: Quadro[] = [];
  const estado: Estado[] = iv.map(() => "");
  const desenha = (fim: number, t: string) => {
    let s = "";
    for (let x = 0; x <= 11; x++) s += texto(x * u + 10, 10, x, "v-indice");
    iv.forEach(([a, b], i) => {
      s += caixa(
        a * u + 11,
        22 + i * 27,
        (b - a) * u - 2,
        23,
        `${a} a ${b}`,
        estado[i],
      );
    });
    if (fim >= 0)
      s += `<path class="v-corte" d="M${fim * u + 10} 20V${22 + iv.length * 27}"/>`;
    quadros.push({ svg: tela(11 * u + 22, 26 + iv.length * 27, s), texto: t });
  };
  desenha(
    -1,
    "Ordene pelo FIM. O que termina primeiro deixa mais espaço para o resto.",
  );
  let fim = 0;
  let pegos = 0;
  iv.forEach(([a, b], i) => {
    const pega = a >= fim;
    estado[i] = pega ? "ativo" : "fora";
    const t = pega
      ? `${a} a ${b} começa depois de ${fim}: pega. Já são ${++pegos}.`
      : `${a} a ${b} começa antes de ${fim}: bate no último escolhido, descarta.`;
    if (pega) fim = b;
    desenha(fim, t);
  });
  return quadros;
}

function fechoConvexo(): Quadro[] {
  const p = [
    [0, 2],
    [1, 0],
    [2, 3],
    [3, 1],
    [4, 5],
    [5, 2],
    [6, 0],
    [7, 3],
    [8, 1],
  ];
  const tl = ([x, y]: number[]): No => ({
    x: 24 + x * 50,
    y: 24 + (5 - y) * 32,
  });
  const cruz = (a: number[], b: number[], c: number[]) =>
    (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0]);
  const quadros: Quadro[] = [];
  const pronto: number[][] = [];
  const desenha = (h: number[][], atual: number[] | null, t: string) => {
    let s = "";
    const liga = (v: number[][], e: Estado) =>
      v.slice(1).forEach((b, i) => {
        const [m, n] = [tl(v[i]), tl(b)];
        s += linha(m.x, m.y, n.x, n.y, e);
      });
    liga(pronto, "feito");
    liga(h, "ativo");
    for (const q of p) {
      const { x, y } = tl(q);
      const e =
        q === atual
          ? "ativo"
          : h.includes(q) || pronto.includes(q)
            ? "feito"
            : "base";
      s += `<g class="v-${e}"><circle cx="${x}" cy="${y}" r="7"/></g>`;
    }
    quadros.push({ svg: tela(448, 208, s), texto: t });
  };
  desenha([], null, "Ordene por x e, no empate, por y.");
  for (const [lista, nome] of [
    [p, "de baixo"],
    [[...p].reverse(), "de cima"],
  ] as const) {
    const h: number[][] = [];
    for (const q of lista) {
      let saiu = 0;
      while (h.length >= 2 && cruz(h.at(-2)!, h.at(-1)!, q) <= 0) {
        h.pop();
        saiu++;
      }
      h.push(q);
      if (saiu)
        desenha(
          h,
          q,
          `Parte ${nome}: chegar aqui viraria à direita. ${saiu > 1 ? `Saem ${saiu} pontos` : "Sai 1 ponto"} do topo até voltar a virar à esquerda.`,
        );
    }
    desenha(h, null, `Parte ${nome} pronta.`);
    if (pronto.length) pronto.pop();
    pronto.push(...h);
  }
  desenha(
    [],
    null,
    "As duas partes juntas são o fecho. Cada ponto entra e sai no máximo uma vez; o custo é o da ordenação.",
  );
  return quadros;
}

function rotacao(): Quadro[] {
  const antes: No[] = [
    { x: 210, y: 24, nome: "y" },
    { x: 130, y: 84, nome: "x" },
    { x: 290, y: 84, nome: "C" },
    { x: 80, y: 144, nome: "A" },
    { x: 180, y: 144, nome: "B" },
  ];
  const depois: No[] = [
    { x: 290, y: 84, nome: "y" },
    { x: 210, y: 24, nome: "x" },
    { x: 340, y: 144, nome: "C" },
    { x: 130, y: 84, nome: "A" },
    { x: 240, y: 144, nome: "B" },
  ];
  const q = (nos: No[], arestas: number[][], t: string): Quadro => ({
    svg: tela(
      420,
      172,
      grafo(
        nos,
        arestas.map(([de, para]) => ({
          de,
          para,
          estado: para === 4 || (de < 2 && para < 2) ? "ativo" : "",
        })),
        { estado: (i) => (i < 2 ? "ativo" : i === 4 ? "feito" : "") },
      ),
    ),
    texto: t,
  });
  return [
    q(
      antes,
      [
        [0, 1],
        [0, 2],
        [1, 3],
        [1, 4],
      ],
      "y está pesado à esquerda. Em ordem: A x B y C.",
    ),
    q(
      depois,
      [
        [1, 3],
        [1, 0],
        [0, 4],
        [0, 2],
      ],
      "Rotação à direita: x sobe, y desce e B troca de pai. Em ordem continua A x B y C, e só 2 ligações mudaram.",
    ),
  ];
}

function trie(): Quadro[] {
  const palavras = ["mar", "mapa", "mato", "sol", "so"];
  type N = { c: string; f: Map<string, N>; fim: boolean; id: number };
  let id = 0;
  const raiz: N = { c: "•", f: new Map(), fim: false, id: id++ };
  const quadros: Quadro[] = [];
  const desenha = (ativos: Set<number>, t: string) => {
    const nos: No[] = [];
    const arestas: { de: number; para: number; estado?: Estado }[] = [];
    const fins: boolean[] = [];
    let folha = 0;
    const poe = (n: N, nivel: number): number => {
      const eu = nos.push({ x: 0, y: 24 + nivel * 52, nome: n.c }) - 1;
      const ativo = ativos.has(n.id);
      fins[eu] = n.fim;
      estados[eu] = ativo ? "ativo" : n.fim ? "feito" : "";
      const xs = [...n.f.values()].map((f) => {
        const filho = poe(f, nivel + 1);
        arestas.push({
          de: eu,
          para: filho,
          estado: ativo && ativos.has(f.id) ? "ativo" : "",
        });
        return nos[filho].x;
      });
      nos[eu].x = xs.length ? (xs[0] + xs.at(-1)!) / 2 : 40 + folha++ * 74;
      return eu;
    };
    const estados: Estado[] = [];
    poe(raiz, 0);
    quadros.push({
      svg: tela(
        300,
        256,
        grafo(nos, arestas, { estado: (i) => estados[i] }) +
          nos
            .filter((_, i) => fins[i])
            .map(({ x, y }) => texto(x + 36, y, "fim", "v-marca"))
            .join(""),
      ),
      texto: t,
    });
  };
  for (const w of palavras) {
    let u = raiz;
    const visto = new Set([u.id]);
    let novos = 0;
    for (const c of w) {
      if (!u.f.has(c)) {
        u.f.set(c, { c, f: new Map(), fim: false, id: id++ });
        novos++;
      }
      u = u.f.get(c)!;
      visto.add(u.id);
    }
    u.fim = true;
    desenha(
      visto,
      `Insere “${w}”: ${novos === 0 ? "nenhum nó novo, só marca o fim" : novos === 1 ? "1 nó novo" : `${novos} nós novos`}. ${novos < w.length ? "O prefixo comum é compartilhado." : ""}`.trim(),
    );
  }
  return quadros;
}

function corteMinimo(): Quadro[] {
  const nos: No[] = [
    { x: 34, y: 105, nome: "s" },
    { x: 160, y: 40, nome: "a" },
    { x: 160, y: 170, nome: "b" },
    { x: 300, y: 40, nome: "c" },
    { x: 300, y: 170, nome: "d" },
    { x: 426, y: 105, nome: "t" },
  ];
  const ar = [
    [0, 1, 7],
    [0, 2, 4],
    [1, 3, 3],
    [2, 4, 6],
    [1, 4, 2],
    [3, 5, 5],
    [4, 5, 8],
  ].map(([de, para, cap]) => ({ de, para, cap, f: 0 }));
  const quadros: Quadro[] = [];
  let total = 0;
  const desenha = (caminho: Set<number>, t: string, lado?: Set<number>) =>
    quadros.push({
      svg: tela(
        460,
        206,
        grafo(
          nos,
          ar.map((a, i) => ({
            de: a.de,
            para: a.para,
            peso: `${a.f}/${a.cap}`,
            estado: caminho.has(i) ? "ativo" : a.f === a.cap ? "feito" : "",
          })),
          {
            dirigido: true,
            estado: (i) => (lado ? (lado.has(i) ? "ativo" : "") : ""),
          },
        ),
      ),
      texto: t,
    });
  desenha(
    new Set(),
    "Cada aresta mostra fluxo/capacidade. Procure um caminho de s a t com sobra em todas.",
  );
  for (;;) {
    const vem: { i: number; ida: boolean }[] = Array(6);
    const fila = [0];
    const visto = new Set([0]);
    for (const u of fila)
      ar.forEach((a, i) => {
        for (const [x, y, sobra, ida] of [
          [a.de, a.para, a.cap - a.f, true],
          [a.para, a.de, a.f, false],
        ] as const)
          if (x === u && sobra > 0 && !visto.has(y)) {
            visto.add(y);
            vem[y] = { i, ida };
            fila.push(y);
          }
      });
    if (!visto.has(5)) {
      const corte = ar.flatMap((a, i) =>
        visto.has(a.de) && !visto.has(a.para) ? [i] : [],
      );
      desenha(
        new Set(corte),
        `Não há mais caminho. De s só se alcança ${[...visto].map((i) => nos[i].nome).join(", ")}. As arestas que saem daí são o corte mínimo: ${corte.map((i) => ar[i].cap).join(" + ")} = ${total}, igual ao fluxo.`,
        visto,
      );
      return quadros;
    }
    let f = INF;
    const caminho: number[] = [];
    const rota = ["t"];
    for (let v = 5; v;) {
      const { i, ida } = vem[v];
      f = Math.min(f, ida ? ar[i].cap - ar[i].f : ar[i].f);
      caminho.push(i);
      v = ida ? ar[i].de : ar[i].para;
      rota.push(String(nos[v].nome));
    }
    for (let v = 5; v;) {
      const { i, ida } = vem[v];
      ar[i].f += ida ? f : -f;
      v = ida ? ar[i].de : ar[i].para;
    }
    total += f;
    desenha(
      new Set(caminho),
      `Caminho ${rota.reverse().join(" → ")}: passa ${f}, a menor sobra. Fluxo total ${total}.`,
    );
  }
}

export const visuais: Record<string, () => Quadro[]> = {
  "busca-binaria": buscaBinaria,
  janela,
  "prefixo-2d": prefixo2d,
  "pilha-monotonica": pilhaMonotonica,
  "merge-sort": mergeSort,
  heap,
  "union-find": unionFind,
  "segment-tree": segmentTree,
  fenwick,
  bfs: bfsGrade,
  dijkstra,
  kahn,
  kruskal,
  mochila,
  edicao,
  lis,
  kmp,
  intervalos,
  "fecho-convexo": fechoConvexo,
  rotacao,
  trie,
  "corte-minimo": corteMinimo,
};
