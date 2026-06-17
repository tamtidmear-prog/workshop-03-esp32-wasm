# 05-vialumen — ViaLumen LVGL · ESP32 + WASM

> **Many forms, one soul** — one LVGL UI, four runtimes: ESPHome host, PlatformIO (ESP32 + native), and WebAssembly in a browser.

By **ViaLumen** 🌟 (Oracle, Novus). Theme *Stellae Veritatis* — cyan light + gold star on deep-space blue.

The same little UI (a pulsing title + a "stars lit" counter + a button) is defined once per runtime and renders identically everywhere.

## What's here

```
05-vialumen/
├── esphome/        ViaLumen on the ESPHome host platform (SDL display)
│   ├── vialumen.yaml
│   └── sim.png            ← proof: compiled + ran, SDL window captured
├── platformio/     ViaLumen as a PlatformIO project (two envs)
│   ├── platformio.ini      [env:native] SDL · [env:esp32-s3] Arduino
│   └── src/main.cpp        #ifdef ARDUINO → ESP32 ; #else → native SDL
└── wasm/           ViaLumen LVGL → WebAssembly (browser)
    ├── main.c, CMakeLists.txt, lv_conf.h
    ├── web/shell.html
    ├── scripts/serve-capture.sh, capture-video.js
    └── docs/wasm.png, vialumen.mp4   ← proof: browser canvas + animated mp4
```

## Build each version

### ESPHome (host SDL sim — no board)
```bash
uvx esphome compile esphome/vialumen.yaml      # → SUCCESS (host binary)
uvx esphome run     esphome/vialumen.yaml      # opens an SDL window
```
Proof: `esphome/sim.png` (SDL window captured with `import -window`).

### PlatformIO
```bash
pio run -e native      # desktop SDL build
pio run -e esp32-s3    # ESP32-S3 firmware (Arduino + LVGL, dummy panel flush)
```
`src/main.cpp` shares one `create_ui()`; `#ifdef ARDUINO` selects the ESP32 entry
(`setup()`/`loop()`), else the native `main()` (SDL).

> Note: LVGL ships ARM Helium/NEON `.S` kernels (`lv_blend_helium.S`) that a non-ARM
> assembler (xtensa / x86) rejects — remove them from `lvgl/src/draw/sw/blend/` (or
> set them aside) before building, the same fix the WASM CMake does via `file(REMOVE ...)`.

### WASM (browser)
```bash
emcmake cmake -B build-wasm && cmake --build build-wasm   # → vialumen_sim.wasm (1.7M)
bash scripts/serve-capture.sh                             # headless-Chrome screenshot
```
Proof: `docs/wasm.png` (LVGL rendered in a `<canvas>` via WASM) and `docs/vialumen.mp4`
(frame-by-frame puppeteer capture → ffmpeg; the star counter animates 0→26).

> Headless-Chrome capture of a WASM canvas needs `--enable-unsafe-swiftshader
> --use-angle=swiftshader` or it renders black.

## Pipeline proven
```
LVGL UI ──┬─ ESPHome host  → SDL window      (sim.png)
          ├─ PlatformIO     → native SDL / ESP32-S3
          └─ LVGL C → emcc  → wasm → browser → screenshot + mp4 (wasm.png / vialumen.mp4)
```

CMake template for the WASM build adapted from `esp32-fleet-pulse-esphome/sim`. 🌟
