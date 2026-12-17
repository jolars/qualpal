# Qualpal <picture><source media="(prefers-color-scheme: light)" srcset="https://raw.githubusercontent.com/jolars/qualpal/refs/heads/main/docs/images/logo.png"> <img alt="Qualpal logo showing five selected colors in a DIN99d point cloud." src="https://raw.githubusercontent.com/jolars/qualpal/refs/heads/main/docs/images/logo-dark.png" align="right" width="220"> </picture>

[![CI](https://github.com/jolars/qualpal/actions/workflows/build-and-test.yml/badge.svg)](https://github.com/jolars/qualpal/actions/workflows/build-and-test.yml)
[![Docs](https://img.shields.io/badge/docs-stable-blue.svg?logo=readthedocs)](https://qualpal.cc/docs/)
[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.17194762.svg)](https://doi.org/10.5281/zenodo.17194762)
[![JOSS](https://joss.theoj.org/papers/10.21105/joss.08936/status.svg)](https://doi.org/10.21105/joss.08936)

Qualpal is a C++ library and command-line tool for generating **distinct color
palettes** for categorical data. Give it a set of candidate colors and a palette
size, and it tries to make even the closest pair of colors in the palette easy
to tell apart.

Try the [web app](https://qualpal.cc/app/) or read the
[documentation](https://qualpal.cc/docs/).

## Highlights

- Sample from HSL or LCHab ranges, supply your own colors, or use a built-in
  palette.
- Account for color vision deficiencies and the background color.
- Add colors to an existing palette while keeping its colors fixed.

## Quick start (C++)

Follow the [installation guide](docs/installation.md) to install and link the
library. This example selects three colors from five candidates.

```cpp
#include <iostream>
#include <qualpal/qualpal.h>

int
main()
{
  auto palette = qualpal::Qualpal{}
                   .setInputHex({ "#e41a1c", "#377eb8", "#4daf4a",
                                  "#984ea3", "#ff7f00" })
                   .generate(3);

  for (const auto& color : palette)
    std::cout << color.hex() << '\n';
}
```

![The selected palette of green, orange, and purple](docs/images/examples/lib_hex.svg)

See [Getting started](https://qualpal.cc/docs/guides/getting_started) to
configure a palette, or browse the
[examples](https://qualpal.cc/docs/guides/examples) and [C++
reference](https://qualpal.cc/packages/cpp/).

## Command line, R, and Python

  | Interface    | Package or guide                                           | Install                                    |
  | ------------ | ---------------------------------------------------------  | ------------------------------------------ |
  | Command line | [Command-line guide](https://qualpal.cc/docs/command-line) | [Installation guide](docs/installation.md) |
  | R            | [`qualpalr`](https://cran.r-project.org/package=qualpalr)  | `install.packages("qualpalr")`             |
  | Python       | [`qualpal`](https://pypi.org/project/qualpal/)             | `python -m pip install qualpal`            |

## Citation

If you use Qualpal in your research, please cite the [JOSS
paper](https://doi.org/10.21105/joss.08936). See [`CITATION.cff`](CITATION.cff)
for citation metadata.

## Contributing

See the [contributor guide](CONTRIBUTING.md) to build, test, or work on the
site. Release notes are available in the [changelog](CHANGELOG.md).

## License

Qualpal is distributed under the [MIT license](LICENSE).
