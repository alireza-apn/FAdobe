#!/usr/bin/env bash
set -e

echo "=== Installing FAdobe for Linux ==="

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BIN_SRC=""

if [ -x "$SCRIPT_DIR/fadobe" ]; then
  BIN_SRC="$SCRIPT_DIR/fadobe"
elif [ -x "$SCRIPT_DIR/fadobe-linux-x86_64" ]; then
  BIN_SRC="$SCRIPT_DIR/fadobe-linux-x86_64"
elif [ -f "$SCRIPT_DIR/fadobe_linux.c" ] && command -v gcc >/dev/null 2>&1; then
  echo "Compiling fadobe from source..."
  gcc -O2 -Wall -Wextra -o "$SCRIPT_DIR/fadobe" "$SCRIPT_DIR/fadobe_linux.c"
  BIN_SRC="$SCRIPT_DIR/fadobe"
else
  echo "Error: fadobe binary not found next to install.sh."
  exit 1
fi

if [ -n "${WAYLAND_DISPLAY:-}" ] || [ "${XDG_SESSION_TYPE:-}" = "wayland" ]; then
  echo "Wayland session detected."
  if ! command -v wl-copy >/dev/null 2>&1; then
    echo "Installing wl-clipboard..."
    if command -v apt-get >/dev/null 2>&1; then
      sudo apt-get update && sudo apt-get install -y wl-clipboard wtype libnotify-bin || true
    elif command -v dnf >/dev/null 2>&1; then
      sudo dnf install -y wl-clipboard wtype libnotify || true
    elif command -v pacman >/dev/null 2>&1; then
      sudo pacman -S --noconfirm wl-clipboard wtype libnotify || true
    fi
  fi
else
  echo "X11 session detected."
  if ! command -v xclip >/dev/null 2>&1 || ! command -v xdotool >/dev/null 2>&1; then
    echo "Installing xclip and xdotool..."
    if command -v apt-get >/dev/null 2>&1; then
      sudo apt-get update && sudo apt-get install -y xclip xdotool libnotify-bin || true
    elif command -v dnf >/dev/null 2>&1; then
      sudo dnf install -y xclip xdotool libnotify || true
    elif command -v pacman >/dev/null 2>&1; then
      sudo pacman -S --noconfirm xclip xdotool libnotify || true
    fi
  fi
fi

mkdir -p "$HOME/.local/bin" "$HOME/.local/share/applications" "$HOME/.local/share/icons/hicolor/256x256/apps"
install -m 755 "$BIN_SRC" "$HOME/.local/bin/fadobe"

if [ -f "$SCRIPT_DIR/fadobe.png" ]; then
  install -m 644 "$SCRIPT_DIR/fadobe.png" "$HOME/.local/share/icons/hicolor/256x256/apps/fadobe.png"
fi

cat > "$HOME/.local/share/applications/fadobe.desktop" <<DESKTOP_EOF
[Desktop Entry]
Type=Application
Name=FAdobe
Comment=Setup FAdobe (Ctrl+Shift+X Persian/Arabic Yeh Converter)
Exec=$HOME/.local/bin/fadobe --setup
Icon=fadobe
Terminal=false
Categories=Utility;
DESKTOP_EOF

"$HOME/.local/bin/fadobe" --setup

echo ""
echo "FAdobe installed successfully!"
echo "Developed with 🤍 by Alireza_apn"
