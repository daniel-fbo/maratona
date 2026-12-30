import starlight from "@astrojs/starlight";
import { defineConfig } from "astro/config";
import { categorias } from "./src/categorias.mjs";

export default defineConfig({
  site: "https://daniel-fbo.github.io",
  base: "/maratona",
  devToolbar: { enabled: false },
  integrations: [
    starlight({
      title: "Maratona",
      description:
        "Consulta de programação competitiva: técnicas, estruturas, grafos, matemática e códigos testados.",
      locales: { root: { label: "Português", lang: "pt-BR" } },
      favicon: "/favicon.svg",
      // Uso pessoal: fora dos buscadores.
      head: [{ tag: "meta", attrs: { name: "robots", content: "noindex" } }],
      expressiveCode: { defaultProps: { frame: "none" } },
      social: [
        {
          icon: "github",
          label: "Repositório",
          href: "https://github.com/daniel-fbo/maratona",
        },
      ],
      editLink: {
        baseUrl: "https://github.com/daniel-fbo/maratona/edit/main/",
      },
      sidebar: [
        { label: "Início", link: "/" },
        { label: "Todos os códigos", link: "/codigos/" },
        { label: "Glossário", link: "/glossario/" },
        ...categorias.map(({ id, nome, paginas }) => ({
          label: nome,
          collapsed: true,
          items: paginas.map((p) => `${id}/${p}`),
        })),
      ],
      components: {
        Header: "./src/components/Cabecalho.astro",
        MarkdownContent: "./src/components/Conteudo.astro",
        SiteTitle: "./src/components/Marca.astro",
      },
      customCss: [
        "@fontsource/dela-gothic-one/latin-400.css",
        "@fontsource/zen-kaku-gothic-new/latin-400.css",
        "@fontsource/zen-kaku-gothic-new/latin-700.css",
        "@fontsource/m-plus-1-code/latin-400.css",
        "@fontsource/m-plus-1-code/latin-700.css",
        "./src/estilos/tema.css",
      ],
    }),
  ],
});
