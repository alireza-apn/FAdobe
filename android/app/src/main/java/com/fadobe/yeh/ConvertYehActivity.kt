package com.fadobe.yeh

import android.app.Activity
import android.content.ClipData
import android.content.ClipboardManager
import android.content.Context
import android.content.Intent
import android.os.Build
import android.os.Bundle
import android.widget.Toast

class ConvertYehActivity : Activity() {
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)

        val currentIntent = intent
        if (currentIntent?.action == Intent.ACTION_PROCESS_TEXT) {
            val text = currentIntent.getCharSequenceExtra(Intent.EXTRA_PROCESS_TEXT)?.toString()
            val isReadOnly = currentIntent.getBooleanExtra(Intent.EXTRA_PROCESS_TEXT_READONLY, false)

            if (!text.isNullOrEmpty()) {
                val persianYeh = '\u06CC' // ی
                val arabicYeh = '\u064A'  // ي

                val convertedText = when {
                    text.contains(persianYeh) -> text.replace(persianYeh, arabicYeh)
                    text.contains(arabicYeh) -> text.replace(arabicYeh, persianYeh)
                    else -> text
                }

                if (convertedText != text) {
                    val prefs = getSharedPreferences(MainActivity.PREFS_NAME, Context.MODE_PRIVATE)
                    val clipboardMode = prefs.getBoolean(MainActivity.KEY_CLIPBOARD_MODE, true)

                    if (clipboardMode || isReadOnly) {
                        val clipboard = getSystemService(Context.CLIPBOARD_SERVICE) as ClipboardManager
                        clipboard.setPrimaryClip(ClipData.newPlainText("FAdobe", convertedText))
                        Toast.makeText(
                            applicationContext,
                            "تبدیل و کپی شد — جایگذاری (Paste) بزنید",
                            Toast.LENGTH_SHORT
                        ).show()
                        setResult(RESULT_CANCELED)
                    } else {
                        val resultIntent = Intent()
                        resultIntent.putExtra(Intent.EXTRA_PROCESS_TEXT, convertedText)
                        setResult(RESULT_OK, resultIntent)
                    }
                } else {
                    setResult(RESULT_CANCELED)
                }
            }
        }

        finish()
        @Suppress("DEPRECATION")
        if (Build.VERSION.SDK_INT < Build.VERSION_CODES.UPSIDE_DOWN_CAKE) {
            overridePendingTransition(0, 0)
        }
    }
}
