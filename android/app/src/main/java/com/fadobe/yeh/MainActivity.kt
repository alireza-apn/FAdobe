package com.fadobe.yeh

import android.app.Activity
import android.content.ComponentName
import android.content.Context
import android.content.Intent
import android.content.pm.PackageManager
import android.graphics.Color
import android.graphics.Typeface
import android.graphics.drawable.GradientDrawable
import android.net.Uri
import android.os.Bundle
import android.provider.Settings
import android.util.TypedValue
import android.view.Gravity
import android.view.View
import android.widget.Button
import android.widget.ImageView
import android.widget.LinearLayout
import android.widget.ScrollView
import android.widget.Switch
import android.widget.TextView

class MainActivity : Activity() {

    companion object {
        const val PREFS_NAME = "fadobe_prefs"
        const val KEY_CLIPBOARD_MODE = "clipboard_safe_mode"
    }

    private lateinit var componentName: ComponentName
    private lateinit var statusBadge: TextView
    private lateinit var toggleSwitch: Switch
    private lateinit var modeBadge: TextView
    private lateinit var modeSwitch: Switch

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)

        componentName = ComponentName(this, ConvertYehActivity::class.java)
        val prefs = getSharedPreferences(PREFS_NAME, Context.MODE_PRIVATE)

        val scroll = ScrollView(this).apply {
            setBackgroundColor(Color.parseColor("#0F172A"))
            isFillViewport = true
        }

        val root = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            gravity = Gravity.CENTER_HORIZONTAL
            setBackgroundColor(Color.parseColor("#0F172A"))
            setPadding(dp(22), dp(36), dp(22), dp(28))
            layoutDirection = View.LAYOUT_DIRECTION_RTL
        }

        val iconView = ImageView(this).apply {
            setImageResource(R.mipmap.ic_launcher)
            val size = dp(88)
            layoutParams = LinearLayout.LayoutParams(size, size).apply {
                bottomMargin = dp(14)
            }
        }
        root.addView(iconView)

        val titleView = TextView(this).apply {
            text = "FAdobe"
            setTextColor(Color.WHITE)
            setTextSize(TypedValue.COMPLEX_UNIT_SP, 28f)
            typeface = Typeface.DEFAULT_BOLD
            gravity = Gravity.CENTER
        }
        root.addView(titleView)

        val subtitleView = TextView(this).apply {
            text = "تبدیل سریع «ی» فارسی ↔ «ي» عربی در منوی انتخاب متن"
            setTextColor(Color.parseColor("#94A3B8"))
            setTextSize(TypedValue.COMPLEX_UNIT_SP, 14f)
            gravity = Gravity.CENTER
            layoutParams = LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.WRAP_CONTENT,
                LinearLayout.LayoutParams.WRAP_CONTENT
            ).apply {
                topMargin = dp(6)
                bottomMargin = dp(24)
            }
        }
        root.addView(subtitleView)

        // Settings Card
        val card = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            background = cardBg("#1E293B", "#334155")
            setPadding(dp(20), dp(18), dp(20), dp(18))
            layoutParams = LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT,
                LinearLayout.LayoutParams.WRAP_CONTENT
            )
        }

        // Row 1: Enable/Disable in text selection menu
        val row1 = LinearLayout(this).apply {
            orientation = LinearLayout.HORIZONTAL
            gravity = Gravity.CENTER_VERTICAL
            layoutParams = LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT,
                LinearLayout.LayoutParams.WRAP_CONTENT
            )
        }

        val labelCol1 = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            layoutParams = LinearLayout.LayoutParams(0, LinearLayout.LayoutParams.WRAP_CONTENT, 1f)
        }

        val switchLabel = TextView(this).apply {
            text = "نمایش در منوی انتخاب متن"
            setTextColor(Color.WHITE)
            setTextSize(TypedValue.COMPLEX_UNIT_SP, 16f)
            typeface = Typeface.DEFAULT_BOLD
        }
        labelCol1.addView(switchLabel)

        statusBadge = TextView(this).apply {
            setTextSize(TypedValue.COMPLEX_UNIT_SP, 13f)
            layoutParams = LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.WRAP_CONTENT,
                LinearLayout.LayoutParams.WRAP_CONTENT
            ).apply {
                topMargin = dp(4)
            }
        }
        labelCol1.addView(statusBadge)

        toggleSwitch = Switch(this).apply {
            isChecked = isTextActionEnabled()
            setOnCheckedChangeListener { _, isChecked ->
                setTextActionEnabled(isChecked)
                updateStatusUI(isChecked)
            }
        }

        row1.addView(labelCol1)
        row1.addView(toggleSwitch)
        card.addView(row1)

        // Divider
        val divider = View(this).apply {
            setBackgroundColor(Color.parseColor("#334155"))
            layoutParams = LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT,
                dp(1)
            ).apply {
                topMargin = dp(16)
                bottomMargin = dp(16)
            }
        }
        card.addView(divider)

        // Row 2: Adobe Connect Safe Mode (Clipboard copy instead of buggy direct replace)
        val row2 = LinearLayout(this).apply {
            orientation = LinearLayout.HORIZONTAL
            gravity = Gravity.CENTER_VERTICAL
            layoutParams = LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT,
                LinearLayout.LayoutParams.WRAP_CONTENT
            )
        }

        val labelCol2 = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            layoutParams = LinearLayout.LayoutParams(0, LinearLayout.LayoutParams.WRAP_CONTENT, 1f)
        }

        val modeLabel = TextView(this).apply {
            text = "حالت سازگار با Adobe Connect"
            setTextColor(Color.WHITE)
            setTextSize(TypedValue.COMPLEX_UNIT_SP, 15f)
            typeface = Typeface.DEFAULT_BOLD
        }
        labelCol2.addView(modeLabel)

        modeBadge = TextView(this).apply {
            setTextSize(TypedValue.COMPLEX_UNIT_SP, 12.5f)
            setLineSpacing(dp(3).toFloat(), 1f)
            layoutParams = LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.WRAP_CONTENT,
                LinearLayout.LayoutParams.WRAP_CONTENT
            ).apply {
                topMargin = dp(4)
            }
        }
        labelCol2.addView(modeBadge)

        val initialClipboardMode = prefs.getBoolean(KEY_CLIPBOARD_MODE, true)
        modeSwitch = Switch(this).apply {
            isChecked = initialClipboardMode
            setOnCheckedChangeListener { _, isChecked ->
                prefs.edit().putBoolean(KEY_CLIPBOARD_MODE, isChecked).apply()
                updateModeUI(isChecked)
            }
        }

        row2.addView(labelCol2)
        row2.addView(modeSwitch)
        card.addView(row2)
        root.addView(card)

        // Guide Card for Android's "Manage apps" menu restriction
        val guideCard = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            background = cardBg("#172554", "#1D4ED8")
            setPadding(dp(18), dp(16), dp(18), dp(16))
            layoutParams = LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT,
                LinearLayout.LayoutParams.WRAP_CONTENT
            ).apply {
                topMargin = dp(16)
            }
        }

        val guideTitle = TextView(this).apply {
            text = "راهنمای فعال‌سازی در برخی گوشی‌ها (Manage apps)"
            setTextColor(Color.parseColor("#93C5FD"))
            setTextSize(TypedValue.COMPLEX_UNIT_SP, 14f)
            typeface = Typeface.DEFAULT_BOLD
        }
        guideCard.addView(guideTitle)

        val guideBody = TextView(this).apply {
            text = "در اندروید جدید (به‌ویژه رابط‌هایی مثل One UI)، سیستم‌عامل نمایش گزینه‌های منوی انتخاب متن را کنترل می‌کند و اجازه بازکردن مستقیم «Manage apps» را به اپلیکیشن‌ها نمی‌دهد.\n\n" +
                "اگر گزینه «تبدیل ی / ي» را نمی‌بینید:\n" +
                "۱. داخل یک کادر متنی (مثل Adobe Connect) متنی را انتخاب کنید.\n" +
                "۲. روی سه‌نقطه (⋮) کنار Copy/Paste بزنید.\n" +
                "۳. گزینه Manage apps را انتخاب و FAdobe (تبدیل ی / ي) را فعال کنید."
            setTextColor(Color.parseColor("#E2E8F0"))
            setTextSize(TypedValue.COMPLEX_UNIT_SP, 13f)
            setLineSpacing(dp(4).toFloat(), 1f)
            layoutParams = LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT,
                LinearLayout.LayoutParams.WRAP_CONTENT
            ).apply {
                topMargin = dp(8)
            }
        }
        guideCard.addView(guideBody)

        val settingsBtn = Button(this).apply {
            text = "باز کردن تنظیمات برنامه"
            isAllCaps = false
            setTextColor(Color.WHITE)
            setTextSize(TypedValue.COMPLEX_UNIT_SP, 14f)
            background = GradientDrawable().apply {
                setColor(Color.parseColor("#2563EB"))
                cornerRadius = dp(12).toFloat()
            }
            layoutParams = LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT,
                dp(44)
            ).apply {
                topMargin = dp(14)
            }
            setOnClickListener {
                openAppSettings()
            }
        }
        guideCard.addView(settingsBtn)
        root.addView(guideCard)

        val spacer = View(this).apply {
            layoutParams = LinearLayout.LayoutParams(0, 0, 1f)
        }
        root.addView(spacer)

        val versionView = TextView(this).apply {
            text = "نسخه ۲.۱.۳"
            setTextColor(Color.parseColor("#64748B"))
            setTextSize(TypedValue.COMPLEX_UNIT_SP, 12f)
            gravity = Gravity.CENTER
            layoutParams = LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.WRAP_CONTENT,
                LinearLayout.LayoutParams.WRAP_CONTENT
            ).apply {
                topMargin = dp(24)
            }
        }
        root.addView(versionView)

        val aboutView = TextView(this).apply {
            text = "Developed with \uD83E\uDD0D by Alireza_apn"
            setTextColor(Color.parseColor("#94A3B8"))
            setTextSize(TypedValue.COMPLEX_UNIT_SP, 13f)
            gravity = Gravity.CENTER
            layoutDirection = View.LAYOUT_DIRECTION_LTR
            layoutParams = LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.WRAP_CONTENT,
                LinearLayout.LayoutParams.WRAP_CONTENT
            ).apply {
                topMargin = dp(6)
            }
        }
        root.addView(aboutView)

        updateStatusUI(toggleSwitch.isChecked)
        updateModeUI(initialClipboardMode)
        scroll.addView(root)
        setContentView(scroll)
    }

    override fun onResume() {
        super.onResume()
        val enabled = isTextActionEnabled()
        toggleSwitch.isChecked = enabled
        updateStatusUI(enabled)
    }

    private fun openAppSettings() {
        val intent = Intent(Settings.ACTION_APPLICATION_DETAILS_SETTINGS).apply {
            data = Uri.fromParts("package", packageName, null)
        }
        startActivity(intent)
    }

    private fun isTextActionEnabled(): Boolean {
        val state = packageManager.getComponentEnabledSetting(componentName)
        return state != PackageManager.COMPONENT_ENABLED_STATE_DISABLED
    }

    private fun setTextActionEnabled(enabled: Boolean) {
        val newState = if (enabled) {
            PackageManager.COMPONENT_ENABLED_STATE_ENABLED
        } else {
            PackageManager.COMPONENT_ENABLED_STATE_DISABLED
        }
        packageManager.setComponentEnabledSetting(
            componentName,
            newState,
            PackageManager.DONT_KILL_APP
        )
    }

    private fun updateStatusUI(enabled: Boolean) {
        if (enabled) {
            statusBadge.text = "فعال — آماده نمایش در منوی انتخاب متن"
            statusBadge.setTextColor(Color.parseColor("#34D399"))
        } else {
            statusBadge.text = "غیرفعال — از منوی انتخاب متن پنهان شده است"
            statusBadge.setTextColor(Color.parseColor("#F87171"))
        }
    }

    private fun updateModeUI(clipboardMode: Boolean) {
        if (clipboardMode) {
            modeBadge.text = "کپی خودکار در کلیپ‌بورد (جلوگیری از تکرار کلمات در Adobe Connect)"
            modeBadge.setTextColor(Color.parseColor("#38BDF8"))
        } else {
            modeBadge.text = "جایگزینی مستقیم متن (مناسب کروم، تلگرام و برنامه‌های استاندارد)"
            modeBadge.setTextColor(Color.parseColor("#CBD5E1"))
        }
    }

    private fun cardBg(fillHex: String, strokeHex: String): GradientDrawable {
        return GradientDrawable().apply {
            setColor(Color.parseColor(fillHex))
            cornerRadius = dp(18).toFloat()
            setStroke(dp(1), Color.parseColor(strokeHex))
        }
    }

    private fun dp(value: Int): Int {
        return TypedValue.applyDimension(
            TypedValue.COMPLEX_UNIT_DIP,
            value.toFloat(),
            resources.displayMetrics
        ).toInt()
    }
}
