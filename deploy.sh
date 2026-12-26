#!/usr/bin/env bash
set -euo pipefail

cd -- "$(dirname -- "${BASH_SOURCE[0]}")"

command -v meson > /dev/null
command -v linuxdeploy > /dev/null

rm -rf -- AppDir

DESTDIR="$PWD/AppDir" meson install -C build_release

linuxdeploy --appdir AppDir --output appimage
