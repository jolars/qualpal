# Getting started {#getting-started}

The main API of qualpal is a builder-style interface that allows you to
configure the color palette generation process step by step. See
[Installation](installation.md) to install and link the library.

## Input Colorspace

The only required setting is the input color space, which defines the
set of colors that can be selected from. There are currently
three different ways to specify the input color space:

- **Colorspace**: Specify a subspace of either the HSL or LCHab (HCL)
  color spaces, by defining ranges for hue, saturation, and lightness (HSL)
  or hue, chroma, and lightness (HCL).
- **RGB**: Specify a set of RGB colors.
- **Predefined**: Use one of the predefined color palettes, such as
  `"Vermeer:PearlEarring"`.

To specify the input color space using HSL, you can define ranges for
hue, saturation, and lightness. For example, to create a color palette
with colors sampled from the HSL color space, you can use the following code:

```cpp
#include <qualpal/qualpal.h>
using namespace qualpal;

auto pal = Qualpal{}
             .setInputColorspace({ -170, 60 }, { 0, 0.7 }, { 0.2, 0.8 })
             .generate(5);
```

In this case, qualpal will generate a number of color points (by default 1000)
in the specified HSL color space using a Halton pseudo-random sequence.

![Five colors from the HSL color space](images/examples/hsl_pal.png)

Use `setInputColorspaceRegions` to draw from several ranges in one palette.
This example samples reds and oranges alongside cyans and blues.

```cpp
auto warm_and_cool = Qualpal{}
                       .setInputColorspaceRegions(
                         {
                           { { 0, 60 }, { 0.5, 1.0 }, { 0.3, 0.7 } },
                           { { 180, 240 }, { 0.5, 1.0 }, { 0.3, 0.7 } },
                         },
                         ColorspaceType::HSL)
                       .generate(8);
```

You can also specify the input color space using LCHab (HCL) by defining
ranges for hue, chroma, and lightness. For example:

```cpp
auto qp = Qualpal{}.setInputColorspace({ 0, 360 },
                                       { 20, 80 },
                                       { 30, 70 },
                                       ColorspaceType::LCHab);
```

In LCHab, lightness ranges from 0 to 100, and chroma is nonnegative.

To generate the actual colors, you can then call the `generate` method
with the desired number of colors:

```cpp
std::vector<colors::RGB> pal = qp.generate(5);
```

To specify the input color space using RGB, you can provide a list of RGB
colors. For example:

```cpp
qp.setInputRGB({ colors::RGB("#ff0000"),
                 colors::RGB("#00ff00"),
                 colors::RGB("#0000ff") });
```

And finally, to use a predefined color palette, you can
use the `setInputPalette` method:

```cpp
qp.setInputPalette("Pokemon:Porygon");
auto pal = qp.generate(4);
```

![Four colors from the Pokemon Porygon palette](images/examples/lib_porygon.png)

## Color Vision Deficiency

A key feature of qualpal is its ability to generate color palettes
that are accessible to users with color vision deficiencies (CVD).
qualpal simulates the effects of CVD on the input colors using the
physiologically-based model by Machado et al. (2009).

Qualpal supports simulation for deuteranomaly, protanomaly,
and tritanomaly. You can specify the severity of the CVD
using a value between 0 and 1, where 0 means no CVD and 1 means
complete color vision deficiency.

When you specify multiple CVD types, qualpal evaluates each independently
and selects colors that remain distinguishable under **all** specified
conditions (including normal vision). This guarantees universal
accessibility---the palette works well for everyone.

For example, to generate a palette accessible to users with deuteranomaly:

```cpp
auto cvd_pal = Qualpal{}
                 .setInputColorspace({ -50, 200 }, { 0.4, 0.8 }, { 0.3, 0.7 })
                 .setCvd({ { "deutan", 0.7 } })
                 .generate(5);
```

![Five colors from HSL with deuteranomaly simulation](images/examples/cli_hsl2.png)

The simulation is numerically stable and fast.

## Background Color

When generating color palettes for visualizations, it is often important
to consider the background color against which the colors will be displayed.
This matters especially for scatter plots or other visualizations where
the canvas color is dominant. qualpal allows you to specify a background color
to ensure that the selected colors are distinct from it. You can set the background
color using the `setBackground` method:

```cpp
qp.setBackground(colors::RGB("#ffffff")); // white background
```

Set the background explicitly when you need the palette to stand out
against it. For a dark chart, pass a color such as `"#000000"`.

## Palette Extension

You can extend an existing palette by keeping some colors fixed and adding more
distinct colors from a candidate set. For example:

```cpp
#include <qualpal/qualpal.h>
using namespace qualpal;

std::vector<colors::RGB> fixed = {
  colors::RGB("#e41a1c"), // Red
  colors::RGB("#377eb8"), // Blue
};

std::vector<colors::RGB> input = {
  colors::RGB("#4daf4a"), // Green
  colors::RGB("#984ea3"), // Purple
  colors::RGB("#ff7f00"), // Orange
  colors::RGB("#ffff33"), // Yellow
};

auto ext_pal = Qualpal{}.setInputRGB(input).extend(fixed, 4);
```

`ext_pal` now contains the fixed colors plus two more distinct colors from
input.

## Adjacent colors {#adjacent-colors}

For a bar chart, adjacent bars can be easier to distinguish when their colors
are far apart. Enable `setOptimizeAdjacency(true)` in C++ or pass
`--optimize-adjacency` on the command line.

```cpp
auto bars = qualpal::Qualpal{}
              .setInputPalette("ColorBrewer:Set2")
              .setOptimizeAdjacency(true)
              .generate(6);
```

This optional step reorders the selected colors after generation. It tries
to increase the smallest difference between consecutive colors using your
metric and color vision settings. When extending a palette, it keeps the
existing colors in place and includes the transition to the first new color.

## References

- Machado, Gustavo. M., Oliveira, Manuel. M., & Fernandes, Leandro. A. (2009).
  A physiologically-based model for simulation of color vision deficiency.
  IEEE Transactions on Visualization and Computer Graphics, 15(6), 1291–1298.
  <https://doi.org/10.1109/tvcg.2009.113>
