#!/bin/sh
# AppImage entry point: install bundled themes/catpacks/flags on first use,
# then start the real launcher with the normal UnholyPrism data directory.
set -e

APPDIR="$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)"
DATA_DIR="${XDG_DATA_HOME:-$HOME/.local/share}/UnholyPrism"
BUNDLED="$APPDIR/usr/share/unholyprism"

if [ -d "$BUNDLED" ]; then
    mkdir -p "$DATA_DIR"
    for name in themes catpacks flags; do
        if [ -d "$BUNDLED/$name" ]; then
            mkdir -p "$DATA_DIR/$name"
            # Never overwrite files the user already has; add only missing ones.
            cp -rn "$BUNDLED/$name/." "$DATA_DIR/$name/" 2>/dev/null || true
        fi
    done
fi

export UNHOLYPRISM_DATA_DIR="$DATA_DIR"
export LD_LIBRARY_PATH="$APPDIR/usr/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
export QT_PLUGIN_PATH="$APPDIR/usr/plugins${QT_PLUGIN_PATH:+:$QT_PLUGIN_PATH}"
export QT_QPA_PLATFORM_PLUGIN_PATH="$APPDIR/usr/plugins/platforms"
exec "$APPDIR/usr/bin/unholyprism-bin" "$@"
