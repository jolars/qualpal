# The Algorithm {#algorithm}

## Overview

qualpal is designed to generate perceptually distinct color
palettes. It does so by starting wit a set of input (candidate) colors,
which can be either

- a predefined set of RGB colors (or any other colors that can be converted to RGB,
  e.g., hex colors or HSL colors),
- sampled from (part of) the HSL or LCHab color spaces, or
- one of the predefined color palettes in the library, such as
  `"ColorBrewer:Set2"`

In case of the second option, using the HSL color space, qualpal uses a Halton
pseudo-random sequence to distribute colors evenly in the specified color space,
ensuring a uniform distribution of colors across the hue, saturation, and
lightness dimensions.

::: {.component name="algorithm-plots" props='{"view":"hsl"}'}

![HSL color space](images/hsl_sampling.svg)

:::

The next step is to figure out which of the candidate colors are
maximally distinct from each other. To do so, we first need to measure
the distances between all candidate colors.

## Measuring Color Difference

In order to figure our which colors are maximally distinct, qualpal constructs
a distance matrix that contains the pairwise distances, in terms of some color
difference metric, between all candidate colors. By default, qualpal uses the
CIEDE2000 metric, which is current standard of the International Commission on
Illumination (CIE) for color difference measurement.

Since this formula is quite complex, however, there is alternative metrics. For
instance, qualpal also includes the possibility to use the DIN99d metric (Cui
et al. 2002), which is based on simple Euclidean distance in the DIN99d color
space. In this case, the candidate colors are projected into the DIN99d color
space, which is a perceptually uniform color space, which means that the
Euclidean distances between colors in this space correspond to the perceived
color differences. This makes computing the full color difference matrix
efficient. To further improve the distance metric, we also apply a power
function to the computed distances, as suggested by Huang et al. (2015).

::: {.component name="algorithm-plots" props='{"view":"progression"}'}

![The same candidate colors in RGB, XYZ, and DIN99d](images/color_space_progression.svg)

:::

## Farthest Point Sampling

The problem of selecting a set of points (in our case colors) that are
maximally distinct is known as the max-min $k$-dispersion problem, which is
NP-hard. Even for, say, a required palette of 10 colors and 100 candidate
colors, solving this problem exactly would be intractable.

Instead, qualpal uses a heuristic algorithm based on the
basic idea of _farthest point_ sampling in (Schlömer et al. 2011).

Letting `n` be the desired size of the palette and
`m`, the algorithm works as follows:

```
P <- 1:n // Selected palette
C <- (n + 1):m // Candidate set
D <- Color difference matrix
repeat
  for i in P
    // Put point i back into the candidate set
    C = C ∪ {i}
    P = P \ {i}

    // Find the point j in C that is farthest from all points in P
    j = P ∪ {argmax_{c in C} min_{p \in P} D[c, p]}

    // Move point j from C to P
    P = P ∪ {j}
    C = C \ {j}
  end for
until P does not change
```

Iteratively, we put one point from our current palette (P) back into the
candidate set (C) and check all distances between the points in C to those in P
to find the point with the maximum minimum distance. We continue until P does
not change (which is guaranteed to happen eventually), which means that none of
the candidate points were able to provide an improvement. Let's see how this
works on the same data set we used above.

The algorithm is guaranteed to converge, and the result is a set of colors that
are (approximately) maximally distinct from each other, according to the
computed distance matrix.

For the running example, the algorithm would select the following colors.

::: {.component name="algorithm-plots" props='{"view":"selected"}'}

![Selected colors in DIN99d space](images/selected_colors.svg)

:::

You can see the computed color palette in the following image.

::: {.component name="algorithm-plots" props='{"view":"palette"}'}

![Final color palette](images/palette_strip.svg)

:::

As far as the complexity of the algorithm is concerned, it is

- **Distance Matrix**: O(n²) for n candidate colors
- **Sampling**: O(n) to sample n colors from the distance matrix
- **Farthest Point Sampling**: O(kn²) where k is the number of colors to select
  (since we need to compute distances for each selected color against all others)

## Color Vision Deficiency Simulation

A key feature of qualpal is the ability to generate color palettes
that are accessible to people with color vision deficiencies (CVD).
To do so, qualpal simulates the effects of CVD on the input (RGB) colors
by applying a color vision deficiency model from Machado et al. (2009).
This model simulates the effects of protanopia, deuteranopia, and tritanopia
(or any combination of these) on the input colors, with selected severity.

When multiple CVD types are specified, qualpal computes separate distance
matrices for normal vision and each CVD type independently, then takes the
element-wise minimum across all matrices. This ensures that the resulting
palette is distinguishable for **all** viewers: those with normal vision
and those with any of the specified CVD types. The algorithm uses the
most conservative (minimum) distance to guarantee universal accessibility.

## Background Color

The motivating example for qualpal was to generate color palettes
for visualization of categorical data, in which case
there is typically a background color to consider as well. If
the colors are too bright, then they may not be visible against or dinstinc
enough from the background color. qualpal therefore also supports
specifying a background color, which ensures that the
selected colors are distinct from the background color as well.

## Aesthetic Considerations

One thing that qualpal does _not_ do is to consider aesthetic
considerations when selecting colors. It has no notion of
color harmony, complementary colors, or any other aesthetic
considerations. The focus is purely on maximizing the perceptual
distinctiveness of the selected colors.

If aesthetic considerations are important, however, then it is
also possible to use qualpal to improve on existing color palettes, for
instance by taking a predefined color palette (such as `"ColorBrewer:Set2"`),
and tweaking it by picking out (and ordering) the $n$ most distinct colors
as well as ensuring that the colors are distinct from a given background color
and accessible to people with color vision deficiencies.

Since input in hex format is supported, it is also easy to use qualpal
on any existing color palette outside of the library.

## References

- Cui, G., Luo, M. R., Rigg, B., Roesler, G., & Witt, K. (2002). Uniform
  colour spaces based on the DIN99 colour-difference formula. Color Research &
  Application, 27(4), 282–290. <https://doi.org/10.1002/col.10066>
- Huang, M., Cui, G., Melgosa, M., Sánchez-Marañón, M., Li, C., Luo, M. R., & Liu, H.
  (2015). Power functions improving the performance of color-difference formulas.
  Optics Express, 23(1), 597–610. <https://doi.org/10.1364/OE.23.000597>
- Machado, Gustavo. M., Oliveira, Manuel. M., & Fernandes, Leandro. A. (2009).
  A physiologically-based model for simulation of color vision deficiency.
  IEEE Transactions on Visualization and Computer Graphics, 15(6), 1291–1298.
  <https://doi.org/10.1109/tvcg.2009.113>
- Schlömer, T., Heck, D., & Deussen, O. (2011). Farthest-point optimized point
  sets with maximized minimum distance. Proceedings of the ACM SIGGRAPH
  Symposium on High Performance Graphics, 135–142.
  <https://doi.org/10.1145/2018323.2018345>
