package com.fadobe.yeh

import android.app.Activity
import android.content.Intent
import android.os.Bundle

class ConvertYehActivity : Activity() {
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)

        val currentIntent = intent
        if (currentIntent?.action == Intent.ACTION_PROCESS_TEXT) {
            val text = currentIntent.getCharSequenceExtra(Intent.EXTRA_PROCESS_TEXT)?.toString()
            val isReadOnly = currentIntent.getBooleanExtra(Intent.EXTRA_PROCESS_TEXT_READONLY, false)

            if (!text.isNullOrEmpty() && !isReadOnly) {
                val persianYeh = '\u06CC' // ی
                val arabicYeh = '\u064A'  // ي

                val convertedText = when {
                    text.contains(persianYeh) -> text.replace(persianYeh, arabicYeh)
                    text.contains(arabicYeh) -> text.replace(arabicYeh, persianYeh)
                    else -> text
                }

                if (convertedText != text) {
                    val resultIntent = Intent()
                    resultIntent.putExtra(Intent.EXTRA_PROCESS_TEXT, convertedText)
                    setResult(RESULT_OK, resultIntent)
                }
            }
        }

        finish()
    }
}
