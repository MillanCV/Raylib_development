# Raylib Pixel Art Template

A minimal template for 2D pixel art games using [raylib](https://www.raylib.com/).

**Supported targets:**
- Raspberry Pi (headless, no desktop — DRM/KMS display backend)
- Browser (WebAssembly via Emscripten)

> This template is not designed for Linux desktop, Windows, or macOS.
> It assumes the specific setup described below.

---

## How This Setup Works

### Native — Raspberry Pi Headless

raylib is compiled with the **DRM/KMS backend**, which writes directly to the framebuffer without needing X11, Wayland, or any desktop environment. The Pi boots to a terminal and the game takes over the HDMI output.

Audio goes through HDMI via ALSA (`ALSA_CARD=vc4hdmi0`).

**Installed at:** `/usr/local/lib/libraylib.so` (version 6.0.0)

To compile raylib from source with DRM support:
```bash
git clone https://github.com/raysan5/raylib.git
cd raylib/src
make PLATFORM=PLATFORM_DRM
sudo make install
```

Dependencies for DRM backend:
```bash
sudo apt install libdrm-dev libegl-dev libgles2-dev
```

### Web — WebAssembly

raylib is compiled as a static library using Emscripten, located at:
```
../raylib/build_wasm/raylib/libraylib.a
```

To build it:
```bash
cd raylib
mkdir build_wasm && cd build_wasm
emcmake cmake .. -DPLATFORM=Web
make
```

emsdk is installed at `~/emsdk/`. To activate it:
```bash
source ~/emsdk/emsdk_env.sh
```

---

## Project Structure

```
my_game/
├── main.c              # Game logic and render loop
├── Makefile            # Build targets: native, web, clean
├── index.html          # Web shell: centered canvas + fullscreen button
└── resources/
    ├── PressStart2P.ttf  # 8-bit font (copy from another project)
    └── ...               # Sprites, sounds, music
```

---

## Getting Started

1. Copy this folder:
   ```bash
   cp -r template/ my_game/
   cd my_game/
   ```

2. Copy the font:
   ```bash
   cp ../cube_gamepad/resources/PressStart2P.ttf resources/
   ```

3. Set your project name at the top of `Makefile`:
   ```makefile
   TARGET = my_game
   ```

4. Update the window title in `main.c` and `<title>` in `index.html`.

5. Build:
   ```bash
   make            # Raspberry Pi native binary
   make web        # WebAssembly
   ```

---

## Build Commands

| Command       | Description                  |
|---------------|------------------------------|
| `make`        | Build native binary (default)|
| `make native` | Same as above                |
| `make web`    | Build WebAssembly + JS       |
| `make clean`  | Remove build artifacts       |

---

## Resolution & Scaling

The game always renders internally at **640×360**.

| Display        | Scale | Notes                              |
|----------------|-------|------------------------------------|
| 1280×720       | ×2    | Pixel-perfect                      |
| 1920×1080      | ×3    | Pixel-perfect                      |
| 3840×2160 (4K) | ×3*   | Capped at 1080p — TV upscales to 4K|

*The Raspberry Pi 4 GPU handles 4K at ~30fps. Capping at 1080p gives stable 60fps.

---

## Web Deployment

After `make web`, serve with a local HTTP server (required for WASM):

```bash
python3 -m http.server 8080
# open http://localhost:8080/index.html
```

---

## Default Controls

| Action | Keyboard     | Gamepad              |
|--------|--------------|----------------------|
| Move   | A/D or ←/→  | Left stick or D-pad  |
| Jump   | Space        | Cross / A            |
| Fire   | Left Ctrl    | Square / X           |
