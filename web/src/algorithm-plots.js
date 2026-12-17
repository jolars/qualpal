import { extent, select } from "d3";
import hsl from "../../build/algorithm-data/data/hsl_points.dat?raw";
import rgb from "../../build/algorithm-data/data/rgb_points.dat?raw";
import xyz from "../../build/algorithm-data/data/xyz_points.dat?raw";
import din from "../../build/algorithm-data/data/din99d_points.dat?raw";
import candidates from "../../build/algorithm-data/data/all_colors.dat?raw";
import paletteSelection from "../../build/algorithm-data/palette-selection.html?raw";
import "./algorithm-plots.css";

function readPoints(source) {
  return source.trim().split("\n").slice(1).map((row, id) => {
    const values = row.trim().split(/\s+/).map(Number);
    return {
      id,
      position: values.slice(0, 3),
      color: "#" + values[3].toString(16).padStart(6, "0"),
      selected: values[4] === 1,
    };
  });
}

const dinAxes = ["L₉₉d", "a₉₉d", "b₉₉d"];
const hslPoints = readPoints(hsl);
for (const point of hslPoints) {
  const [hue, saturation, lightness] = point.position;
  const radians = hue * Math.PI / 180;
  point.position = [saturation * Math.cos(radians), saturation * Math.sin(radians), lightness];
}

const candidatePoints = readPoints(candidates);
const views = {
  hsl: [{ title: "HSL", axes: ["S cos(H)", "S sin(H)", "Lightness"], points: hslPoints }],
  progression: [
    { title: "RGB", axes: ["R", "G", "B"], points: readPoints(rgb) },
    { title: "XYZ", axes: ["X", "Y", "Z"], points: readPoints(xyz) },
    { title: "DIN99d", axes: dinAxes, points: readPoints(din) },
  ],
  selected: [{
    title: "Selected colors in DIN99d",
    axes: dinAxes,
    points: candidatePoints,
    highlight: true,
  }],
};

const initialYaw = 0.65;
const initialPitch = 0.5;
const movement = {
  ArrowLeft: [-0.12, 0],
  ArrowRight: [0.12, 0],
  ArrowUp: [0, -0.12],
  ArrowDown: [0, 0.12],
};

function createScatter(container, { axes, points, highlight }, ink = "currentColor") {
  const svg = container.append("svg").attr("viewBox", "0 0 360 300");

  const bounds = axes.map((_, i) => extent(points, point => point.position[i]));
  const origin = bounds.map(([min]) => min);
  const center = bounds.map(([min, max]) => (min + max) / 2);
  // One scale for all three dimensions preserves the shape of the cloud.
  const scale = 116 / Math.hypot(...bounds.map(([min, max]) => (max - min) / 2));
  const axisEnds = bounds.map(([, max], i) => origin.map((min, j) => i === j ? max : min));
  const lines = svg.append("g")
    .attr("stroke", ink)
    .attr("stroke-width", 1.2)
    .attr("opacity", 0.6)
    .selectAll("line").data(axisEnds).join("line");
  const circles = svg.append("g");
  const labels = svg.append("g")
    .attr("fill", ink)
    .attr("font-size", 15)
    .attr("text-anchor", "middle")
    .selectAll("text").data(axes).join("text").text(d => d);
  function draw(yaw, pitch) {
    const cy = Math.cos(yaw);
    const sy = Math.sin(yaw);
    const cp = Math.cos(pitch);
    const sp = Math.sin(pitch);

    function project(position) {
      const [x, y, z] = position.map((value, i) => (value - center[i]) * scale);
      const depth = x * sy + y * cy;
      return [180 + x * cy - y * sy, 150 - z * cp + depth * sp, depth * cp + z * sp];
    }

    const [ox, oy] = project(origin);
    const ends = axisEnds.map(project);
    lines.attr("x1", ox).attr("y1", oy)
      .attr("x2", (_, i) => ends[i][0])
      .attr("y2", (_, i) => ends[i][1]);
    labels
      .attr("x", (_, i) => ends[i][0])
      .attr("y", (_, i) => ends[i][1] - 8);

    const projected = points.map(point => {
      const [x, y, depth] = project(point.position);
      return { ...point, x, y, depth };
    });
    projected.sort((a, b) => Number(a.selected) - Number(b.selected) || a.depth - b.depth);
    circles.selectAll("circle").data(projected, d => d.id).join("circle")
      .attr("cx", d => d.x.toFixed(2))
      .attr("cy", d => d.y.toFixed(2))
      .attr("r", d => d.selected ? 6 : 2.7)
      .attr("fill", d => d.color)
      .attr("opacity", d => highlight && !d.selected ? 0.22 : 1)
      .attr("stroke", d => d.selected ? ink : null)
      .attr("stroke-width", d => d.selected ? 1.2 : null);
  }

  return { svg, draw };
}

function renderScatter(container, plot, signal) {
  const figure = container.append("figure");
  figure.append("figcaption").text(plot.title);
  const { svg, draw } = createScatter(figure, plot);
  svg
    .attr("role", "group")
    .attr("aria-label", plot.title + " scatter plot. Use arrow keys to rotate.")
    .attr("tabindex", 0);
  let yaw = initialYaw;
  let pitch = initialPitch;
  let pointer = null;

  function rotate(dx, dy) {
    yaw += dx;
    pitch = Math.max(-Math.PI / 2, Math.min(Math.PI / 2, pitch + dy));
    draw(yaw, pitch);
  }

  const target = svg.node();
  target.addEventListener("pointerdown", event => {
    if (pointer || event.button !== 0) return;
    target.setPointerCapture(event.pointerId);
    pointer = { id: event.pointerId, x: event.clientX, y: event.clientY };
  }, { signal });
  target.addEventListener("pointermove", event => {
    if (pointer?.id !== event.pointerId) return;
    rotate((event.clientX - pointer.x) * 0.012, (event.clientY - pointer.y) * 0.012);
    pointer.x = event.clientX;
    pointer.y = event.clientY;
  }, { signal });
  target.addEventListener("lostpointercapture", event => {
    if (pointer?.id === event.pointerId) pointer = null;
  }, { signal });
  target.addEventListener("keydown", event => {
    const rotation = movement[event.key];
    if (!Array.isArray(rotation)) return;
    event.preventDefault();
    rotate(...rotation);
  }, { signal });

  figure.append("button").attr("type", "button").text("Reset view").on("click", () => {
    yaw = initialYaw;
    pitch = initialPitch;
    draw(yaw, pitch);
  });
  draw(yaw, pitch);
}

function renderPalette(container) {
  const colors = candidatePoints.filter(d => d.selected).map(d => d.color);
  const svg = container.append("svg")
    .attr("viewBox", "0 0 500 64")
    .attr("role", "img")
    .attr("aria-label", "Final palette: " + colors.join(", "));
  const width = 500 / colors.length;
  svg.selectAll("rect").data(colors).join("rect")
    .attr("x", (_, i) => i * width)
    .attr("width", width)
    .attr("height", 64)
    .attr("fill", d => d)
    .append("title").text(d => d);
  return svg;
}

export function mount(element, { props, signal }) {
  if (props.view === "selection-algorithm") {
    const root = select(element).append("div")
      .attr("class", "algorithm-selection")
      .attr("role", "region")
      .attr("aria-label", "Discrete palette selection")
      .attr("tabindex", 0)
      .html(paletteSelection);
    return () => { root.remove(); };
  }

  const root = select(element).append("div").attr("class", "algorithm-plots");
  if (props.view === "palette") {
    renderPalette(root);
  } else {
    root.append("p").text("Drag a plot or focus it and use the arrow keys to rotate.");
    const plots = root.append("div").attr("class", "algorithm-scatter-plots");
    for (const plot of views[props.view]) renderScatter(plots, plot, signal);
  }
  return () => { root.remove(); };
}

export function renderStatic(element, view) {
  const container = select(element);
  if (view === "palette") return renderPalette(container).node();

  const plots = views[view];
  const ink = "#24292f";
  const canvas = container.append("svg")
    .attr("viewBox", `0 0 ${plots.length * 360} 326`)
    .attr("font-family", "sans-serif");
  canvas.append("rect")
    .attr("width", "100%")
    .attr("height", "100%")
    .attr("rx", 8)
    .attr("fill", "#ffffff");
  for (const [index, plot] of plots.entries()) {
    const x = index * 360;
    canvas.append("text")
      .attr("x", x + 180)
      .attr("y", 23)
      .attr("fill", ink)
      .attr("font-size", 15)
      .attr("font-weight", 600)
      .attr("text-anchor", "middle")
      .text(plot.title);
    const { svg, draw } = createScatter(canvas, plot, ink);
    svg.attr("x", x).attr("y", 26).attr("width", 360).attr("height", 300);
    draw(initialYaw, initialPitch);
  }
  return canvas.node();
}
