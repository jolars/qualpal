## Contributing

Contributions are welcome! If you have ideas for improvements, bug fixes, or
new features, please open an issue or submit a pull request. For larger
changes, it’s a good idea to discuss your proposal in an issue first.

To contribute code:

1. Fork the repository and create your branch from `main`.
2. Build the project and run the test suite.
3. Open a pull request with a clear description of your changes.

### Build and test

The [installation guide](docs/installation.md) lists the build requirements.
Run `devenv shell` to load the development tools provided by the repository.

```sh
cmake -B build -S . -DBUILD_CLI=ON -DBUILD_TESTING=ON
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

In devenv, you can also use `task test`.

### Documentation and web app

The site build uses Doxygen, CMake, Node.js, Python with `venv`, and R with
`pkgload`, `pkgbuild`, `cpp11`, `roxygen2`, `evaluate`, and `jsonlite`.
See the [Site workflow](.github/workflows/docs.yml) for the versions used in CI.
Install the JavaScript dependencies and the pinned Diplodocus CLI before
building the site.

```sh
npm ci --prefix web
task site:check
```

`task site:check` builds the site in `build/site` and checks the Cloudflare
Workers package. The build pulls the R and Python revisions listed in
[`site/sources.env`](site/sources.env). Update those pins to document a new
release of either binding. Set `DIPLODOCUS` to use a different CLI executable.

Run `task docs:preview` inside devenv to preview the site at
`http://127.0.0.1:8000/`. The task prepares the API sources on its first run.
To rebuild the palette generator as you edit it, run
`npm run build:component --prefix web -- --watch` in a second terminal. Use
`task dev` to work on the Svelte app on its own, and `task plots` to regenerate
the algorithm guide’s static plots.

When changing the WebAssembly bindings, run `task build-wasm` with
[Emscripten](https://emscripten.org/docs/getting_started/downloads.html) active.
To build the bindings directly, run the following commands.

```sh
emcmake cmake -B build/wasm -S . -DBUILD_WASM=ON -DBUILD_TESTING=OFF -DCMAKE_BUILD_TYPE=Release
cmake --build build/wasm --target qualpal_wasm
```

The build refreshes the JavaScript and WebAssembly files under `web/src/`.

Maintainers can publish the combined site with `task site:deploy`. See the
[site rollout instructions](site/rollout.md) for deployment details.

### Code Style

Please format C++ code using `clang-format` before
submitting a pull request. The project includes a `.clang-format` file
and uses the Mozilla style guide as a base, although
not in terms of naming conventions, where (in short)
we instead use upper CamelCase for class names,
lower camelCase for function names, and snake_case for variables.

### Commit Guidelines

Use [Conventional Commits](https://www.conventionalcommits.org/) for all commit messages.
Example:

```
feat(cli): add `--output-delim` option
fix: correct color contrast calculation
```

Qualpal follows [Semantic Versioning](https://semver.org/) and records releases
in the [changelog](CHANGELOG.md).
