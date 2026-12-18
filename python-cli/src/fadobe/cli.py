import argparse
import os
import shutil
import subprocess
import sys
import time

import pyperclip

from . import __version__

PERSIAN_YEH = "\u06CC"  # ی
ARABIC_YEH = "\u064A"   # ي


def convert_text(text: str) -> str:
    if PERSIAN_YEH in text:
        return text.replace(PERSIAN_YEH, ARABIC_YEH)
    if ARABIC_YEH in text:
        return text.replace(ARABIC_YEH, PERSIAN_YEH)
    return text


def is_wayland() -> bool:
    return sys.platform.startswith("linux") and (
        bool(os.environ.get("WAYLAND_DISPLAY"))
        or os.environ.get("XDG_SESSION_TYPE") == "wayland"
    )


def _copy_wayland(text: str) -> bool:
    res = subprocess.run(
        ["wl-copy"],
        input=text,
        text=True,
        encoding="utf-8",
        stdout=subprocess.DEVNULL,
        stderr=subprocess.DEVNULL,
    )
    return res.returncode == 0


def process_selection_wayland() -> None:
    if not shutil.which("wl-paste") or not shutil.which("wl-copy"):
        print(
            "Error: wl-clipboard is required on Wayland. "
            "Install it with: sudo apt install wl-clipboard (or sudo dnf install wl-clipboard).",
            file=sys.stderr,
        )
        return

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

    if not _copy_wayland(converted):
        print("Error: failed to copy converted text with wl-copy.", file=sys.stderr)
        return

    if shutil.which("wtype"):
        time.sleep(0.05)
        subprocess.run(["wtype", "-M", "ctrl", "-k", "v", "-m", "ctrl"])
    else:
        print(
            "Converted text copied to clipboard (install 'wtype' to enable automatic paste).",
            file=sys.stderr,
        )


def process_selection_gui() -> None:
    if is_wayland():
        process_selection_wayland()
        return

    from pynput.keyboard import Controller, Key

    kb_controller = Controller()

    try:
        clipboard_backup = pyperclip.paste()
    except Exception:
        clipboard_backup = ""

    for mod in (Key.ctrl, Key.ctrl_l, Key.ctrl_r, Key.shift, Key.shift_l, Key.shift_r):
        try:
            kb_controller.release(mod)
        except Exception:
            pass

    try:
        # Clear clipboard first so empty selections don't re-paste stale content
        pyperclip.copy("")
        time.sleep(0.05)

        with kb_controller.pressed(Key.ctrl):
            kb_controller.tap("c")

        time.sleep(0.12)
        try:
            selected_text = pyperclip.paste()
        except Exception:
            selected_text = ""

        if not selected_text:
            return

        converted_text = convert_text(selected_text)
        if converted_text == selected_text:
            return

        pyperclip.copy(converted_text)
        time.sleep(0.08)

        with kb_controller.pressed(Key.ctrl):
            kb_controller.tap("v")

        time.sleep(0.25)
    finally:
        try:
            pyperclip.copy(clipboard_backup)
        except Exception:
            pass


def process_clipboard_only() -> None:
    try:
        text = pyperclip.paste()
    except Exception as exc:
        print(f"Error reading clipboard: {exc}", file=sys.stderr)
        sys.exit(1)

    if not text:
        return

    converted = convert_text(text)
    if converted != text:
        try:
            pyperclip.copy(converted)
        except Exception as exc:
            print(f"Error writing clipboard: {exc}", file=sys.stderr)
            sys.exit(1)


def run_daemon(hotkey: str = "<ctrl>+<shift>+x") -> None:
    from pynput import keyboard

    print(
        f"FAdobe is running globally. Press {hotkey} after selecting text "
        "(Ctrl+C in terminal to quit)."
    )
    try:
        with keyboard.GlobalHotKeys({hotkey: process_selection_gui}) as listener:
            listener.join()
    except KeyboardInterrupt:
        print("\nFAdobe stopped.")


def main() -> None:
    parser = argparse.ArgumentParser(
        prog="fadobe",
        description="FAdobe: Convert Persian Yeh (ی) <-> Arabic Yeh (ي) globally for Adobe Connect.",
    )
    parser.add_argument(
        "--version",
        action="version",
        version=f"FAdobe {__version__}",
    )
    parser.add_argument(
        "--once",
        action="store_true",
        help="Convert currently selected text once and exit (recommended for Wayland shortcuts).",
    )
    parser.add_argument(
        "--clipboard",
        action="store_true",
        help="Convert text currently in the clipboard and exit.",
    )
    parser.add_argument(
        "--hotkey",
        default="<ctrl>+<shift>+x",
        help="Global hotkey combination (default: <ctrl>+<shift>+x).",
    )
    args = parser.parse_args()

    if args.clipboard:
        process_clipboard_only()
    elif args.once:
        process_selection_gui()
    else:
        if is_wayland():
            print(
                "Wayland session detected: global background hotkeys are restricted by Wayland.\n"
                "Bind 'fadobe --once' to Ctrl+Shift+X in your system Keyboard Shortcuts instead.",
                file=sys.stderr,
            )
            sys.exit(1)
        run_daemon(args.hotkey)


if __name__ == "__main__":
    main()
