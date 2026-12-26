# Unholy Prism

Форк [PrismLauncher](https://github.com/PrismLauncher/PrismLauncher) с офлайн-аккаунтами, кастомными темами и котиками.

## Возможности

- **Offline-аккаунты Minecraft** — без обязательного входа через Microsoft
- **Темы оформления**: Ocean Blue (по умолчанию), Yellow, Black+Yellow
- **Коты на главном экране** (catpacks)
- Скачивание версий Minecraft и Java
- Русская локализация
- Кастомная иконка приложения

## Сборка

### Linux

```bash
cmake -B build -G Ninja -DLauncher_QT_VERSION_MAJOR=6
cmake --build build
```

### Windows (cross-compile из Linux)

Требуются MinGW-w64 и Qt6 для Windows (MSYS2-пакеты).

```bash
cmake -B build-windows -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE=$PWD/cmake/mingw-msys2-toolchain.cmake \
  -DQt6_DIR=/path/to/msys2/mingw64/lib/cmake/Qt6 \
  -DLauncher_QT_VERSION_MAJOR=6
cmake --build build-windows
```

Готовый `.exe` собирается в `build-windows/`.

## Лицензия

GPL-3.0 — как и у PrismLauncher.
