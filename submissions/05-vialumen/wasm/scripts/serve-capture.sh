#!/usr/bin/env bash
# Serve the WASM build and screenshot the canvas with headless Chrome.
# The --enable-unsafe-swiftshader / --use-angle=swiftshader flags are required or
# the WebGL/SDL canvas renders black in headless (learned from the fleet — ชายกลาง).
set -euo pipefail

DIR="$(cd "$(dirname "$0")/.." && pwd)/build-wasm"
PORT="${PORT:-8099}"
OUT="${OUT:-$(cd "$(dirname "$0")/.." && pwd)/docs/wasm.png}"
URL="http://localhost:${PORT}/vialumen_sim.html"

mkdir -p "$(dirname "$OUT")"
( cd "$DIR" && python3 -m http.server "$PORT" >/tmp/vl_http.log 2>&1 ) &
SERVER=$!
trap 'kill $SERVER 2>/dev/null || true' EXIT
sleep 2

google-chrome --headless=new --no-sandbox --disable-gpu \
  --enable-unsafe-swiftshader --use-angle=swiftshader \
  --window-size=520,360 \
  --virtual-time-budget=5000 \
  --screenshot="$OUT" \
  "$URL"

echo "screenshot -> $OUT"
ls -la "$OUT"
