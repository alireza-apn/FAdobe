#Requires AutoHotkey v2.0
#SingleInstance Force

; FAdobe - Ctrl+Shift+X : Auto replace both directions
; Persian "ی" (U+06CC / 1740) <-> Arabic "ي" (U+064A / 1610)

^+x::
{
    clipboardBackup := ClipboardAll()
    A_Clipboard := ""

    KeyWait("Shift", "T0.5")
    KeyWait("x", "T0.5")
    Send("^c")

    if !ClipWait(0.5) {
        A_Clipboard := clipboardBackup
        return
    }

    selectedText := A_Clipboard
    if (selectedText = "") {
        A_Clipboard := clipboardBackup
        return
    }

    if InStr(selectedText, Chr(1740)) {
        convertedText := StrReplace(selectedText, Chr(1740), Chr(1610))
    }
    else if InStr(selectedText, Chr(1610)) {
        convertedText := StrReplace(selectedText, Chr(1610), Chr(1740))
    }
    else {
        A_Clipboard := clipboardBackup
        return
    }

    A_Clipboard := convertedText
    Sleep(80)
    Send("^v")

    Sleep(250)
    A_Clipboard := clipboardBackup
}
