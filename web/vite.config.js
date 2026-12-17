import { defineConfig } from "vite";
import { svelte } from "@sveltejs/vite-plugin-svelte";
import viteCompression from "vite-plugin-compression";

export default defineConfig(({ mode }) => {
  const algorithm = mode === "algorithm";
  const component = mode === "component" || algorithm;

  return {
    base: component ? "./" : "/app/",
    publicDir: component ? false : "public",
    plugins: [svelte(), !component && viteCompression({ algorithm: "brotliCompress" })],
    build: {
      target: "esnext",
      minify: "oxc",
      cssCodeSplit: !component,
      assetsInlineLimit: 4096,
      ...(component && {
        outDir: algorithm ? "../build/algorithm-plots" : "../build/palette-generator",
        emptyOutDir: true,
        lib: {
          entry: algorithm ? "src/algorithm-plots.js" : "src/component.js",
          formats: ["es"],
          fileName: () => algorithm ? "index.mjs" : "index.js",
          cssFileName: "component",
        },
      }),
    },
    server: {
      fs: {
        allow: [".."],
      },
    },
  };
});
