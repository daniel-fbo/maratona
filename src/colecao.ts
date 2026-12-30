// Códigos lidos no build, com a página em que cada um aparece.
import { getCollection } from "astro:content";
import { categorias } from "./categorias.mjs";
import { lerCodigo } from "./codigos.mjs";

const arquivos = import.meta.glob<string>("/codigo/**/*.{c,cpp,py,sh}", {
  query: "?raw",
  import: "default",
  eager: true,
});

export const base = import.meta.env.BASE_URL.replace(/\/$/, "");

export const codigos = new Map(
  Object.entries(arquivos).map(([arquivo, texto]) => {
    const caminho = arquivo.replace("/codigo/", "");
    const id = caminho.replace(/\.\w+$/, "");
    return [id, { id, caminho, ...lerCodigo(caminho, texto) }] as const;
  }),
);

/** Âncora do código na página. */
export const ancora = (id: string) => `c-${id.split("/").at(-1)}`;

const usos = /^<codigo id="([^"]+)"/gm;

/** Categorias com suas páginas, na ordem do menu, e os códigos de cada uma. */
export async function indice() {
  const docs = new Map((await getCollection("docs")).map((d) => [d.id, d]));
  return categorias.map(({ id, nome, paginas }) => ({
    id,
    nome,
    paginas: paginas.flatMap((p) => {
      const doc = docs.get(`${id}/${p}`);
      if (!doc) return [];
      return {
        id: doc.id,
        url: `${base}/${doc.id}/`,
        titulo: doc.data.title,
        codigos: [...(doc.body ?? "").matchAll(usos)].map(([, c]) => c),
      };
    }),
  }));
}

let onde: Promise<Map<string, string>> | undefined;
/** Endereço da página que mostra cada código. */
export const enderecos = () =>
  (onde ??= indice().then(
    (categorias) =>
      new Map(
        categorias.flatMap((c) =>
          c.paginas.flatMap((p) =>
            p.codigos.map((id) => [id, `${p.url}#${ancora(id)}`] as const),
          ),
        ),
      ),
  ));
