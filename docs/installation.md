# Installation

The C++ library and command-line tool can be built from source on Linux, macOS,
and Windows. For R or Python, see the [qualpalr package on CRAN](https://cran.r-project.org/package=qualpalr)
or the [qualpal package on PyPI](https://pypi.org/project/qualpal/).

## Build from source

You need CMake 3.15 or later and a C++17 compiler. OpenMP is optional and lets
Qualpal run parts of the calculation in parallel. On Unix-like systems, CMake
also builds a CLI manual page if it finds `help2man`.

```sh
git clone https://github.com/jolars/qualpal.git
cd qualpal
cmake -B build -S . -DBUILD_CLI=ON -DBUILD_TESTING=OFF -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
cmake --install build --config Release --prefix "$HOME/.local"
```

Set `-DBUILD_CLI=OFF` when you only need the library. Replace `$HOME/.local` with
your preferred installation prefix. Add the prefix’s `bin` directory to your
`PATH` to run `qualpal --help` from any directory.

## Prebuilt packages

Check [GitHub Releases](https://github.com/jolars/qualpal/releases) for packages
for your platform and architecture. Build from source if the release you want
has no matching package.

| Platform | Package format | How to install |
| --- | --- | --- |
| Debian or Ubuntu | `.deb` | Install the downloaded packages together with `sudo apt install`, passing each local filename with a `./` prefix. |
| Fedora or other RPM-based Linux distributions | `.rpm` | Install the downloaded packages together with your package manager, such as `sudo dnf install`. |
| macOS | `.tar.gz` | Extract the archive and add its `bin` directory to your `PATH`. |
| Windows | `.zip` | Extract the archive and run `qualpal.exe` from its `bin` directory, or add that directory to your `PATH`. |

For split Linux packages, install the runtime library (`libqualpal1`) with the
CLI package (`qualpal`) or the development package (`libqualpal-dev` on
Debian-based systems, `libqualpal-devel` on RPM-based systems). The development
package contains the headers and CMake configuration for C++ projects.

## Use Qualpal in a CMake project

Add these lines after creating your target.

```cmake
find_package(qualpal REQUIRED)
target_link_libraries(your_target PRIVATE qualpal::qualpal)
```

If Qualpal was built with OpenMP, add `find_package(OpenMP REQUIRED)` before
`find_package(qualpal REQUIRED)`. For an installation in a custom location, set
`CMAKE_PREFIX_PATH` to that prefix when configuring your project, for example
`-DCMAKE_PREFIX_PATH="$HOME/.local"`.

Include `<qualpal/qualpal.h>` to access the builder. See
[Getting started](getting_started.md) for your first palette.

## Uninstall a source build

Run the uninstall target from the same build directory you used to install
Qualpal.

```sh
cmake --build build --target uninstall
```
