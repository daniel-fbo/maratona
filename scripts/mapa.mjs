// Resume o conteúdo sem abrir os arquivos.
//   npm run -s mapa                 páginas, com seus códigos
//   npm run -s mapa -- grafos/buscas   seções, tabelas e marcas de uma página
//   npm run -s mapa -- --busca X    linhas das páginas e códigos que citam X
import { lerCodigo } from "../src/codigos.mjs";
import { codigos, paginas } from "./paginas.mjs";

const simples = (t) =>
  t
    .toLowerCase()
    .normalize("NFD")
    .replace(/\p{Diacritic}/gu, "");
const [alvo, ...resto] = process.argv.slice(2);
const marcas = (t) =>
  [...t.matchAll(/^<codigo id="([^"]+)"/gm)].map(([, id]) => id.split("/")[1]);

if (!alvo) {
  for (const p of paginas())
    console.log(`${p.id}  ${marcas(p.texto).join(" ")}`);
} else if (alvo === "--busca") {
  const termo = simples(resto.join(" "));
  if (!termo) throw new Error("Diga o que buscar: --busca dijkstra");
  let achou = 0;
  for (const p of paginas())
    p.texto.split("\n").forEach((l, i) => {
      if (simples(l).includes(termo) && ++achou)
        console.log(
          `src/content/docs/${p.caminho}:${i + 1}  ${l.slice(0, 160)}`,
        );
    });
  for (const c of codigos()) {
    const { titulo, uso } = lerCodigo(c.caminho, c.texto);
    if (simples(`${c.id} ${titulo} ${uso}`).includes(termo) && ++achou)
      console.log(`codigo/${c.caminho}  ${titulo}: ${uso}`);
  }
  if (!achou) console.log("Nada encontrado.");
} else {
  const p = paginas().find(
    (p) => p.id === alvo || p.id.split("/").at(-1) === alvo,
  );
  if (!p) {
    console.error(
      `Não há página "${alvo}". Rode sem argumento para ver todas.`,
    );
    process.exit(1);
  }
  console.log(`src/content/docs/${p.caminho}`);
  p.texto.split("\n").forEach((l, i) => {
    if (/^(#{2,}|<\w)/.test(l) || (/^\|/.test(l) && !/^\| ?-/.test(l)))
      console.log(`${String(i + 1).padStart(4)} ${l.slice(0, 90)}`);
  });
}
