#!/usr/bin/env bash
# Unholy Prism installer (Linux, x86_64)
# Usage: curl -sL https://raw.githubusercontent.com/Eluzaridze/UnholyPrism/main/install.sh | bash
set -euo pipefail

APP_NAME="unholyprism"
BASE_URL="https://github.com/Eluzaridze/UnholyPrism"
APP_IMAGE_URL="$BASE_URL/releases/latest/download/Unholy_Prism-x86_64.AppImage"
ICON_URL="$BASE_URL/raw/main/program_info/org.unholyprism.UnholyPrism_256.png"

INSTALL_DIR="$HOME/.local/bin"
DESKTOP_DIR="$HOME/.local/share/applications"
THEME_DIR="$HOME/.local/share/icons/hicolor"
ICON_DIR="$THEME_DIR/256x256/apps"
TMP_FILE="/tmp/unholyprism-install.AppImage"

echo "=== Unholy Prism installer ==="

# Check architecture
ARCH=$(uname -m)
if [ "$ARCH" != "x86_64" ]; then
    echo "Error: unsupported architecture: $ARCH (x86_64 only)" >&2
    exit 1
fi

# 1. Download AppImage
echo "[1/4] Downloading Unholy Prism..."
curl -fL --retry 3 -o "$TMP_FILE" "$APP_IMAGE_URL"

# 2. Install the binary
echo "[2/4] Installing to $INSTALL_DIR ..."
mkdir -p "$INSTALL_DIR"
mv -f "$TMP_FILE" "$INSTALL_DIR/$APP_NAME"
chmod +x "$INSTALL_DIR/$APP_NAME"

# 3. Desktop entry + icon
echo "[3/4] Installing desktop entry and icon..."
mkdir -p "$DESKTOP_DIR" "$ICON_DIR"
cat > "$DESKTOP_DIR/org.unholyprism.UnholyPrism.desktop" << 'DESKTOP'
[Desktop Entry]
Name=Unholy Prism
Comment=Minecraft instance manager
Exec=unholyprism
Icon=org.unholyprism.UnholyPrism
Type=Application
Categories=Game;
Terminal=false
DESKTOP
curl -fsSL --retry 3 -o "$ICON_DIR/org.unholyprism.UnholyPrism.png" "$ICON_URL"

# Bundled custom themes
THEMES_DIR="$HOME/.local/share/UnholyPrism/themes"
JSON_THEMES="matrix-green cyberpunk sunset royal-purple crimson-red arctic-light teal-ocean lime-hacker golden-hour magenta-dream indigo-night forest-mist toxic vaporwave synthwave mono graphite ember ocean-deep sakura mint-fresh lavender-mist"
for theme in $JSON_THEMES; do
    mkdir -p "$THEMES_DIR/$theme"
    curl -fsSL --retry 3 -o "$THEMES_DIR/$theme/theme.json" "$BASE_URL/raw/main/themes/$theme/theme.json" || true
done
for theme in neon-glow terminal; do
    mkdir -p "$THEMES_DIR/$theme"
    curl -fsSL --retry 3 -o "$THEMES_DIR/$theme/theme.qss" "$BASE_URL/raw/main/themes/$theme/theme.qss" || true
done

# Country flags pack (launcher-wide customization)
FLAGS_DIR="$HOME/.local/share/UnholyPrism/flags"
mkdir -p "$FLAGS_DIR"
for code in us ru gb de fr cn jp kr in br it es pl ua by kz tr nl se pt; do
    curl -fsSL --retry 3 -o "$FLAGS_DIR/$code.png" "$BASE_URL/raw/main/flags/$code.png" || true
done
curl -fsSL --retry 3 -o "$FLAGS_DIR/flags.json" "$BASE_URL/raw/main/flags/flags.json" || true

# 4. Update caches
echo "[4/4] Updating caches..."
update-desktop-database "$DESKTOP_DIR" 2>/dev/null || true
gtk-update-icon-cache "$THEME_DIR" 2>/dev/null || true

echo ""
echo "✅ Unholy Prism installed successfully!"
echo "   Run it with:  unholyprism"
echo "   Or find \"Unholy Prism\" in your application menu."
