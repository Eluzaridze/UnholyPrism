# Unholy Prism

A fork of [PrismLauncher](https://github.com/PrismLauncher/PrismLauncher) with offline accounts, custom themes and cats.

## Features

- **Offline Minecraft accounts** — no mandatory Microsoft login
- **Themes**: Ocean Blue (default), Yellow, Black+Yellow
- **Cats on the home screen** (catpacks)
- Minecraft and Java version downloading
- Russian localization
- Custom application icon

## Downloads

Prebuilt binaries are attached to the [latest release](https://github.com/Eluzaridze/UnholyPrism/releases):

- **Linux**: `Unholy_Prism-x86_64.AppImage`
- **Windows**: `UnholyPrism-Windows.zip` (exe + all required DLLs) or the standalone `unholyprism.exe`

## Building

### Linux

```bash
cmake -B build -G Ninja -DLauncher_QT_VERSION_MAJOR=6
cmake --build build
```

### Windows (cross-compile from Linux)

Requires MinGW-w64 and Qt6 for Windows (MSYS2 packages).

```bash
cmake -B build-windows -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE=$PWD/cmake/mingw-msys2-toolchain.cmake \
  -DQt6_DIR=/path/to/msys2/mingw64/lib/cmake/Qt6 \
  -DLauncher_QT_VERSION_MAJOR=6
cmake --build build-windows
```

The ready `.exe` is built into `build-windows/`.

Additional docs and migration notes live in [`docs/`](docs/).

## License

GPL-3.0 — same as PrismLauncher.
