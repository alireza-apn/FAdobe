#!/usr/bin/env python3
import os
import shutil
import subprocess
import sys
import time

PERSIAN_YEH = "\u06CC"  # ی
ARABIC_YEH = "\u064A"   # ي


def convert_text(text: str) -> str:
    if PERSIAN_YEH in text:
        return text.replace(PERSIAN_YEH, ARABIC_YEH)
    if ARABIC_YEH in text:
        return text.replace(ARABIC_YEH, PERSIAN_YEH)
    return text


def is_wayland() -> bool:
    return bool(os.environ.get("WAYLAND_DISPLAY")) or (
        os.environ.get("XDG_SESSION_TYPE") == "wayland"
    )


def _run_copy(cmd: list[str], text: str) -> bool:
    # Redirect stdout/stderr to DEVNULL so daemons like xclip/wl-copy don't hang pipes
    res = subprocess.run(
        cmd,
        input=text,
        text=True,
        encoding="utf-8",
        stdout=subprocess.DEVNULL,
        stderr=subprocess.DEVNULL,
    )
    return res.returncode == 0


def run_wayland() -> None:
    if not shutil.which("wl-paste") or not shutil.which("wl-copy"):
        print(
            "Install wl-clipboard: sudo dnf install wl-clipboard (or sudo apt install wl-clipboard)",
            file=sys.stderr,
        )
        sys.exit(1)

    res = subprocess.run(
        ["wl-paste", "--primary", "--no-newline"],
        capture_output=True,
        text=True,
        encoding="utf-8",
        errors="replace",
    )
    if res.returncode != 0 or not res.stdout:
        return

    selected = res.stdout
    converted = convert_text(selected)
    if converted == selected:
        return

    if not _run_copy(["wl-copy"], converted):
        print("Error: failed to copy converted text with wl-copy.", file=sys.stderr)
        sys.exit(1)

    if shutil.which("wtype"):
        time.sleep(0.05)
        subprocess.run(["wtype", "-M", "ctrl", "-k", "v", "-m", "ctrl"])
    else:
        print(
            "Converted text copied to clipboard (install 'wtype' to enable automatic paste).",
            file=sys.stderr,
        )


def run_x11() -> None:
    if not shutil.which("xclip") or not shutil.which("xdotool"):
        print(
            "Install xclip and xdotool: sudo dnf install xclip xdotool (or sudo apt install xclip xdotool)",
            file=sys.stderr,
        )
        sys.exit(1)

    backup_res = subprocess.run(
        ["xclip", "-o", "-selection", "clipboard"],
        capture_output=True,
        text=True,
        encoding="utf-8",
        errors="replace",
    )
    clipboard_backup = backup_res.stdout if backup_res.returncode == 0 else None

    res = subprocess.run(
        ["xclip", "-o", "-selection", "primary"],
        capture_output=True,
        text=True,
        encoding="utf-8",
        errors="replace",
    )
    if res.returncode != 0 or not res.stdout:
        return

    selected = res.stdout
    converted = convert_text(selected)
    if converted == selected:
        return

    if not _run_copy(["xclip", "-i", "-selection", "clipboard"], converted):
        print("Error: failed to copy converted text with xclip.", file=sys.stderr)
        sys.exit(1)

    time.sleep(0.05)
    subprocess.run(["xdotool", "key", "--clearmodifiers", "ctrl+v"])

    if clipboard_backup is not None:
        time.sleep(0.25)
        _run_copy(["xclip", "-i", "-selection", "clipboard"], clipboard_backup)


if __name__ == "__main__":
    if is_wayland():
        run_wayland()
    else:
        run_x11()
