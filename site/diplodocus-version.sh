#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")/.."
version="$(sed -nE 's|^[[:blank:]]+url:[[:blank:]]+github:jolars/diplodocus/(v[0-9]+\.[0-9]+\.[0-9]+)[[:blank:]]*$|\1|p' devenv.yaml)"
if ! [[ "$version" =~ ^v[0-9]+\.[0-9]+\.[0-9]+$ ]]; then
  echo "Expected one exact Diplodocus release tag in devenv.yaml" >&2
  exit 1
fi

if [[ ${1:-} == --check-lock ]] &&
   ! jq -e --arg version "$version" '
     .nodes[.nodes[.root].inputs.diplodocus] | .original.ref == $version
   ' devenv.lock >/dev/null; then
  echo "Run 'devenv update diplodocus' and commit devenv.lock for $version" >&2
  exit 1
fi

printf '%s\n' "$version"
