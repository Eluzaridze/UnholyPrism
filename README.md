# Unholy Prism

**Unholy Prism** is a fork of [PrismLauncher](https://github.com/PrismLauncher/PrismLauncher) — a free and open-source Minecraft instance manager.

It keeps all the good parts of PrismLauncher and adds offline accounts, custom themes and cats on the home screen.

## Features

- **Offline Minecraft accounts** — no mandatory Microsoft login, play with a local profile
- **24 custom themes** to choose from (Ocean Blue default, Yellow, Black+Yellow, Matrix Green, Cyberpunk, Vaporwave, and many more) — switch them in **Settings → Appearance → Application Theme**. Your own themes can be added as folders with `theme.json` or `.qss` files in `~/.local/share/UnholyPrism/themes/`
- **Cats on the home screen** (catpacks)
- Download Minecraft and Java versions directly from the launcher
- Russian localization
- Custom application icon

## Themes

Switch themes in **Settings → Appearance → Application Theme**. Each theme shows a country flag next to its name; custom themes can set it with the `"flag"` field in `theme.json` (country code, e.g. `"us"`).

**Built-in:** Ocean Blue (default), Yellow, Black+Yellow, System, Dark, Bright + all Qt styles (Fusion, Windows…).

**Custom JSON themes (22):** Arctic Light, Crimson Red, Cyberpunk, Ember, Forest Mist, Golden Hour, Graphite, Indigo Night, Lavender Mist, Lime Hacker, Magenta Dream, Matrix Green, Mint Fresh, Mono Chrome, Ocean Deep, Royal Purple, Sakura, Sunset Orange, Synthwave, Teal Ocean, Toxic, Vaporwave

**Flag themes (20):** one per country, colors taken from the national flag — Brazil Flag, Belarus Flag, China Flag, Germany Flag, Spain Flag, France Flag, UK Flag, India Flag, Italy Flag, Japan Flag, South Korea Flag, Kazakhstan Flag, Netherlands Flag, Poland Flag, Portugal Flag, Russia Flag, Sweden Flag, Turkey Flag, Ukraine Flag, USA Flag

**Custom QSS themes (2):** Neon Glow, Terminal

Full theme files live in [`themes/`](themes/).

### Screenshots

| Ocean Blue | Dark |
|---|---|
| ![Ocean Blue theme](docs/screenshots/theme-blue.png) | ![Dark theme](docs/screenshots/theme-black.png) |
| Crimson Red | Dark + cats |
| ![Crimson Red theme](docs/screenshots/theme-red.png) | ![Dark theme with cats](docs/screenshots/theme-dark.png) |

## Quick install (Linux, terminal)

One command — downloads and installs Unholy Prism into your system (`~/.local/bin`, desktop entry and icon included):

```bash
curl -sL https://raw.githubusercontent.com/Eluzaridze/UnholyPrism/main/install.sh | bash
```

Or via git clone:

```bash
git clone --depth 1 https://github.com/Eluzaridze/UnholyPrism.git /tmp/unholyprism-install
bash /tmp/unholyprism-install/install.sh
```

After installation run `unholyprism` or find "Unholy Prism" in your application menu.

## Download & Install

Prebuilt binaries are attached to the [latest release](https://github.com/Eluzaridze/UnholyPrism/releases/latest).

### Linux (AppImage)

1. Download `Unholy_Prism-x86_64.AppImage`.
2. Make it executable:

   ```bash
   chmod +x Unholy_Prism-x86_64.AppImage
   ```

3. Run it:

   ```bash
   ./Unholy_Prism-x86_64.AppImage
   ```

The AppImage is self-contained — all Qt libraries are bundled inside.

### Windows (single-file exe)

1. Download `unholyprism.exe`.
2. Just run it. On start it extracts all required files (Qt libraries, plugins) to `%TEMP%\UnholyPrism\` and then launches the launcher automatically. **No zip, no additional files needed.**

> The launcher itself needs Java to start Minecraft instances. Unholy Prism can download a compatible Java version automatically when you add an instance.

## Building from source

### Linux

Requirements: CMake, Ninja, Qt 6.8+, a C++23 compiler, JDK 8+.

```bash
cmake -B build -G Ninja -DLauncher_QT_VERSION_MAJOR=6
cmake --build build
```

The binary is built as `build/unholyprism`.

### Windows (cross-compile from Linux)

Requirements: MinGW-w64, Qt 6 for Windows (MSYS2 packages), the supplied toolchain file `cmake/mingw-msys2-toolchain.cmake`.

```bash
cmake -B build-windows -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE=$PWD/cmake/mingw-msys2-toolchain.cmake \
  -DQt6_DIR=/path/to/msys2/mingw64/lib/cmake/Qt6 \
  -DLauncher_QT_VERSION_MAJOR=6
cmake --build build-windows
```

The ready executable is built as `build-windows/unholyprism.exe`.

## Project structure

- `launcher/` — application source code
- `program_info/` — branding, icons, desktop and Metainfo files
- `cmake/` — build scripts and the MinGW toolchain file
- `docs/` — additional documentation and migration notes
- `flags/` — country flag pack (20 flags + `flags.json` manifest) for themes and launcher-wide customization

## License

GPL-3.0 — same as PrismLauncher. See `LICENSE`.
