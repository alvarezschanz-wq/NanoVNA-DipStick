#!/usr/bin/env bash
# Install the exact MP0 reference compiler, without sudo or changes to the system PATH.
set -euo pipefail
if [[ $# != 1 || "$(uname -s)" != Linux || "$(uname -m)" != x86_64 ]]; then
    echo "Usage (Linux x86_64 / WSL): $0 <installation-directory>" >&2
    exit 2
fi
version=14.2.1-1.1
name=xpack-arm-none-eabi-gcc-$version
archive=$name-linux-x64.tar.gz
sha=ed8c7d207a85d00da22b90cf80ab3b0b2c7600509afadf6b7149644e9d4790a6
dest=$(realpath -m "$1")
if [[ -e "$dest/$name" ]]; then
    echo "Refusing to overwrite $dest/$name; use a new directory." >&2
    exit 1
fi
mkdir -p "$dest"
tmp=$(mktemp -d "$dest/.toolchain.XXXXXX")
trap 'rm -f "$tmp/$archive"; rmdir "$tmp" 2>/dev/null || true' EXIT
curl --fail --location --silent --show-error --retry 3 \
    "https://github.com/xpack-dev-tools/arm-none-eabi-gcc-xpack/releases/download/v$version/$archive" -o "$tmp/$archive"
printf '%s  %s\n' "$sha" "$tmp/$archive" | sha256sum -c -
tar -xzf "$tmp/$archive" -C "$dest"
"$dest/$name/bin/arm-none-eabi-gcc" --version | sed -n '1p'
printf 'Add this directory to PATH: %s\n' "$dest/$name/bin"
