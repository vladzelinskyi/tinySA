#!/usr/bin/env bash
set -euo pipefail

REPO_ROOT="$(cd "$(dirname "$0")/.." && pwd)"
podman run --rm -v "${REPO_ROOT}:/work:Z" tinysa-build:11.3 make TARGET=F303 "$@"