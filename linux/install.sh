#!/usr/bin/env bash
set -e

echo "=== Installing FAdobe v2.1.3 for Linux ==="

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BIN_SRC=""

if [ -x "$SCRIPT_DIR/fadobe" ]; then
  BIN_SRC="$SCRIPT_DIR/fadobe"
elif [ -f "$SCRIPT_DIR/fadobe_linux.c" ] && command -v gcc >/dev/null 2>&1; then
  echo "Compiling fadobe from source..."
  gcc -O2 -Wall -Wextra -o "$SCRIPT_DIR/fadobe" "$SCRIPT_DIR/fadobe_linux.c"
  BIN_SRC="$SCRIPT_DIR/fadobe"
else
  echo "Error: fadobe binary not found next to install.sh."
  exit 1
fi

IS_WAYLAND=0
if [ -n "${WAYLAND_DISPLAY:-}" ] || [ "${XDG_SESSION_TYPE:-}" = "wayland" ]; then
  IS_WAYLAND=1
fi

if [ "$IS_WAYLAND" -eq 1 ]; then
  echo "Wayland session detected (installing wl-clipboard + ydotool for auto-paste)..."
  if command -v apt-get >/dev/null 2>&1; then
    sudo apt-get update
    sudo apt-get install -y wl-clipboard ydotool ydotoold libnotify-bin || sudo apt-get install -y wl-clipboard ydotool libnotify-bin || true
  elif command -v dnf >/dev/null 2>&1; then
    sudo dnf install -y wl-clipboard ydotool libnotify || true
  elif command -v pacman >/dev/null 2>&1; then
    sudo pacman -S --noconfirm --needed wl-clipboard ydotool libnotify || true
  fi

  # Configure /dev/uinput permission and ydotoold so auto-paste works on KDE Plasma & GNOME Wayland
  if command -v ydotool >/dev/null 2>&1; then
    echo "Configuring uinput permissions for ydotool..."
    echo 'KERNEL=="uinput", MODE="0660", GROUP="input", OPTIONS+="static_node=uinput"' | sudo tee /etc/udev/rules.d/80-fadobe-uinput.rules >/dev/null
    sudo udevadm control --reload-rules && sudo udevadm trigger || true
    sudo usermod -aG input "$USER" || true
    sudo chmod 0666 /dev/uinput 2>/dev/null || true

    if systemctl list-unit-files 2>/dev/null | grep -q '^ydotoold\.service'; then
      sudo systemctl enable --now ydotoold.service || true
    elif systemctl --user list-unit-files 2>/dev/null | grep -q '^ydotool\.service'; then
      systemctl --user enable --now ydotool.service || true
    elif command -v ydotoold >/dev/null 2>&1 && ! pgrep -x ydotoold >/dev/null 2>&1; then
      nohup ydotoold >/dev/null 2>&1 &
    fi
  fi
else
  echo "X11 session detected (installing xclip + xdotool)..."
  if command -v apt-get >/dev/null 2>&1; then
    sudo apt-get update
    sudo apt-get install -y xclip xdotool libnotify-bin || true
  elif command -v dnf >/dev/null 2>&1; then
    sudo dnf install -y xclip xdotool libnotify || true
  elif command -v pacman >/dev/null 2>&1; then
    sudo pacman -S --noconfirm --needed xclip xdotool libnotify || true
  fi
fi

# Install binary to /usr/local/bin so it is always in PATH
sudo install -m 755 "$BIN_SRC" /usr/local/bin/fadobe

mkdir -p "$HOME/.local/share/applications" "$HOME/.local/share/icons/hicolor/256x256/apps"
if [ -f "$SCRIPT_DIR/fadobe.png" ]; then
  install -m 644 "$SCRIPT_DIR/fadobe.png" "$HOME/.local/share/icons/hicolor/256x256/apps/fadobe.png"
fi

cat > "$HOME/.local/share/applications/fadobe.desktop" <<DESKTOP_EOF
[Desktop Entry]
Type=Application
Name=FAdobe
Comment=Setup FAdobe (Ctrl+Shift+X Persian/Arabic Yeh Converter)
Exec=/usr/local/bin/fadobe --setup
Icon=fadobe
Terminal=false
Categories=Utility;
DESKTOP_EOF

# Register Ctrl+Shift+X automatically for KDE Plasma / GNOME / XFCE
/usr/local/bin/fadobe --setup

echo ""
echo "FAdobe installed successfully! Press Ctrl+Shift+X after selecting text."
if [ "$IS_WAYLAND" -eq 1 ]; then
  echo "Note: If auto-paste doesn't trigger immediately on Wayland, log out and log back in once so the 'input' group takes effect."
fi
echo "Developed with 🤍 by Alireza_apn"
