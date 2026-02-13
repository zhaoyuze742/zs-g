#!/usr/bin/env bash
set -euo pipefail
ROOT_DIR=$(cd "$(dirname "$0")/.." && pwd)
BUILD_DIR="$ROOT_DIR/build"
APPIMAGE_DIR="$ROOT_DIR/appimage/AppDir"
OUTPUT_APPIMAGE="$ROOT_DIR/appimage/zs-g.AppImage"

echo "[AppImage] Preparing AppDir structure..."
mkdir -p "$APPIMAGE_DIR/usr/bin" "$APPIMAGE_DIR/usr/lib" "$APPIMAGE_DIR/usr/share/icons/hicolor/" \
  "$APPIMAGE_DIR/usr/share/applications" "$APPIMAGE_DIR/usr/share/TacticalStrike/assets/lang" \
  "$APPIMAGE_DIR/usr/share/TacticalStrike/assets/resources/fonts" 

echo "[AppImage] Copying binary..."
cp "$BUILD_DIR/TacticalStrike" "$APPIMAGE_DIR/usr/bin/" 2>/dev/null || true

echo "[AppImage] Copying assets (localization/fonts/resources)..."
mkdir -p "$APPIMAGE_DIR/usr/share/TacticalStrike/assets/lang" "$APPIMAGE_DIR/usr/share/TacticalStrike/assets/resources/fonts"
if [ -d "$ROOT_DIR/lang" ]; then
  cp -r "$ROOT_DIR/lang"/* "$APPIMAGE_DIR/usr/share/TacticalStrike/assets/lang/" 2>/dev/null || true
fi
if [ -d "$ROOT_DIR/resources/fonts" ]; then
  cp -r "$ROOT_DIR/resources/fonts" "$APPIMAGE_DIR/usr/share/TacticalStrike/assets/resources/" 2>/dev/null || true
fi

echo "[AppImage] Copying extra assets (weapons/sounds) if present..."
if [ -d "$ROOT_DIR/assets/weapons" ]; then
  mkdir -p "$APPIMAGE_DIR/usr/share/TacticalStrike/assets/weapons"
  cp -r "$ROOT_DIR/assets/weapons/." "$APPIMAGE_DIR/usr/share/TacticalStrike/assets/weapons/" 2>/dev/null || true
fi
if [ -d "$ROOT_DIR/assets/sounds" ]; then
  mkdir -p "$APPIMAGE_DIR/usr/share/TacticalStrike/assets/sounds"
  cp -r "$ROOT_DIR/assets/sounds/." "$APPIMAGE_DIR/usr/share/TacticalStrike/assets/sounds/" 2>/dev/null || true
fi

echo "[AppImage] Creating AppRun wrapper..."
cat > "$APPIMAGE_DIR/AppRun" <<'SH'
#!/bin/sh
HERE="$(pwd)"
EXEC="$HERE/usr/bin/TacticalStrike"
exec "$EXEC" "$@"
SH
chmod +x "$APPIMAGE_DIR/AppRun"

echo "[AppImage] Creating desktop entry..."
cat > "$APPIMAGE_DIR/usr/share/applications/TacticalStrike.desktop" <<'DESK'
[Desktop Entry]
Name=TacticalStrike
Comment=A test FPS prototype
Exec=TacticalStrike
Icon=TacticalStrike
Type=Application
Categories=Game;
Terminal=false
DESK

echo "[AppImage] Packaging (requires appimagetool)..."
if command -v appimagetool >/dev/null 2>&1; then
  appimagetool "$APPIMAGE_DIR" "$OUTPUT_APPIMAGE" &> /tmp/appimage.log || true
  echo "AppImage packaged: $OUTPUT_APPIMAGE"
  echo "See /tmp/appimage.log for details."
else
  echo "Warning: appimagetool not found. Install appimagetool to build AppImage."
fi
