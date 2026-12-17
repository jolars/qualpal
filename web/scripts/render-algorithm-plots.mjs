import { writeFile } from "node:fs/promises";
import { parseHTML } from "linkedom";
import { renderStatic } from "../../build/algorithm-plots/index.mjs";

const { document } = parseHTML("<html><body></body></html>");
const output = new URL("../../docs/images/", import.meta.url);

for (const [view, filename] of [
  ["hsl", "hsl_sampling.svg"],
  ["progression", "color_space_progression.svg"],
  ["selected", "selected_colors.svg"],
  ["palette", "palette_strip.svg"],
]) {
  const svg = renderStatic(document.createElement("div"), view);
  svg.setAttribute("xmlns", "http://www.w3.org/2000/svg");
  await writeFile(new URL(filename, output), svg.toString() + "\n");
}
