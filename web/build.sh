#!/bin/sh
# Builds the browser version into site/. Needs zig, or: pip install ziglang
set -eu
cd "$(dirname "$0")/.."
zig=${ZIG:-$(command -v zig || echo "python3 -m ziglang")}
work=$(mktemp -d)
trap 'rm -r "$work"' EXIT

# A quarter of the pixels keeps slower laptops and phones smooth.
cp -r src libft "$work"
sed -i 's/_WIDTH 1920/_WIDTH 960/; s/_HEIGHT 1080/_HEIGHT 540/' "$work/src/settings.h"

mkdir -p site
$zig cc -target wasm32-wasi -O3 -flto -s -w -fno-sanitize=undefined -Wl,-z,stack-size=4194304 \
	-D_WASI_EMULATED_MMAN -Dopen=web_open -Dread=web_read -Dclose=web_close \
	-Iweb/include -I"$work/src" -I"$work/src/graphics" -I"$work/src/parser" -I"$work/src/arena" -I"$work/libft" \
	$(find "$work" -name '*.c') web/mlx_web.c -lwasi-emulated-mman -o site/cub3d.wasm

cp -r textures maps web/index.html web/style.css web/play.js web/mlx.js web/oxanium* site
rm site/maps/2.cub site/maps/test.cub
cp web/preview.png site
cd site
printf '{"program": "cub3d", "start": "maps/ring.cub", "files": [%s]}\n' \
	"$(find textures maps -type f | sort | sed 's/.*/"&"/' | paste -sd,)" > files.json
echo "Done. Try it with: python3 -m http.server --directory site"
