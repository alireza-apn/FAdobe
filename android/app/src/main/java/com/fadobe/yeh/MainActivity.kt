package com.fadobe.yeh

import android.app.Activity
import android.content.ComponentName
import android.content.pm.PackageManager
import android.graphics.Color
import android.graphics.Typeface
import android.graphics.drawable.GradientDrawable
import android.os.Bundle
import android.util.TypedValue
import android.view.Gravity
import android.view.View
import android.widget.ImageView
import android.widget.LinearLayout
import android.widget.Switch
import android.widget.TextView

class MainActivity : Activity() {

    private lateinit var componentName: ComponentName
    private lateinit var statusBadge: TextView
    private lateinit var toggleSwitch: Switch

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)

        componentName = ComponentName(this, ConvertYehActivity::class.java)

        val root = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            gravity = Gravity.CENTER
            setBackgroundColor(Color.parseColor("#0F172A"))
            setPadding(dp(24), dp(36), dp(24), dp(36))
            layoutDirection = View.LAYOUT_DIRECTION_RTL
        }

        val iconView = ImageView(this).apply {
            setImageResource(R.mipmap.ic_launcher)
            val size = dp(92)
            layoutParams = LinearLayout.LayoutParams(size, size).apply {
                bottomMargin = dp(16)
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
                bottomMargin = dp(28)
            }
        }
        root.addView(subtitleView)

        val cardBg = GradientDrawable().apply {
            setColor(Color.parseColor("#1E293B"))
            cornerRadius = dp(20).toFloat()
            setStroke(dp(1), Color.parseColor("#334155"))
        }

        val card = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            background = cardBg
            setPadding(dp(20), dp(20), dp(20), dp(20))
            layoutParams = LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT,
                LinearLayout.LayoutParams.WRAP_CONTENT
            )
        }

        val row = LinearLayout(this).apply {
            orientation = LinearLayout.HORIZONTAL
            gravity = Gravity.CENTER_VERTICAL
            layoutParams = LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT,
                LinearLayout.LayoutParams.WRAP_CONTENT
            )
        }

        val labelCol = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            layoutParams = LinearLayout.LayoutParams(0, LinearLayout.LayoutParams.WRAP_CONTENT, 1f)
        }

        val switchLabel = TextView(this).apply {
            text = "نمایش در منوی انتخاب متن"
            setTextColor(Color.WHITE)
            setTextSize(TypedValue.COMPLEX_UNIT_SP, 16f)
            typeface = Typeface.DEFAULT_BOLD
        }
        labelCol.addView(switchLabel)

        statusBadge = TextView(this).apply {
            setTextSize(TypedValue.COMPLEX_UNIT_SP, 13f)
            layoutParams = LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.WRAP_CONTENT,
                LinearLayout.LayoutParams.WRAP_CONTENT
            ).apply {
                topMargin = dp(4)
            }
        }
        labelCol.addView(statusBadge)

        toggleSwitch = Switch(this).apply {
            isChecked = isTextActionEnabled()
            setOnCheckedChangeListener { _, isChecked ->
                setTextActionEnabled(isChecked)
                updateStatusUI(isChecked)
            }
        }

        row.addView(labelCol)
        row.addView(toggleSwitch)
        card.addView(row)

        val divider = View(this).apply {
            setBackgroundColor(Color.parseColor("#334155"))
            layoutParams = LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT,
                dp(1)
            ).apply {
                topMargin = dp(16)
                bottomMargin = dp(14)
            }
        }
        card.addView(divider)

        val hintView = TextView(this).apply {
            text = "در Adobe Connect یا هر کادر متنی، متن را انتخاب کنید، سه‌نقطه (⋮) را بزنید و گزینه «تبدیل ی / ي» را لمس کنید."
            setTextColor(Color.parseColor("#CBD5E1"))
            setTextSize(TypedValue.COMPLEX_UNIT_SP, 13f)
            setLineSpacing(dp(4).toFloat(), 1f)
        }
        card.addView(hintView)

        root.addView(card)

        val versionView = TextView(this).apply {
            text = "نسخه ۲.۰.۰"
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

        updateStatusUI(toggleSwitch.isChecked)
        setContentView(root)
    }

    override fun onResume() {
        super.onResume()
        val enabled = isTextActionEnabled()
        toggleSwitch.isChecked = enabled
        updateStatusUI(enabled)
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
            statusBadge.text = "فعال — در منوی انتخاب متن نمایش داده می‌شود"
            statusBadge.setTextColor(Color.parseColor("#34D399"))
        } else {
            statusBadge.text = "غیرفعال — از منوی انتخاب متن پنهان شده است"
            statusBadge.setTextColor(Color.parseColor("#F87171"))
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
