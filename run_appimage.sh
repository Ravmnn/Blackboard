#!/usr/bin/env bash
set -euo pipefail

cd -- "$(dirname -- "${BASH_SOURCE[0]}")"

command -v meson > /dev/null
command -v linuxdeploy > /dev/null

build_dir="$PWD/build_appimage_debug"
if [[ ! -f "$build_dir/build.ninja" ]]; then
    meson setup "$build_dir" --buildtype=debug --prefix=/usr --native-file clang-config.ini
fi

meson compile -C "$build_dir"

package_dir="$(mktemp -d)"
trap 'rm -rf -- "$package_dir"' EXIT

DESTDIR="$package_dir/AppDir" meson install -C "$build_dir" --no-rebuild
OUTPUT="$package_dir/Blackboard.AppImage" linuxdeploy --appdir "$package_dir/AppDir" --output appimage

"$package_dir/Blackboard.AppImage" "$@"
