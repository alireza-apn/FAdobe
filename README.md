&lt;div align=&quot;center&quot;&gt;

&lt;img src=&quot;assets/icon.png&quot; alt=&quot;FAdobe Icon&quot; width=&quot;128&quot; height=&quot;128&quot; /&gt;

# FAdobe

### تبدیل هوشمند، فوق‌سبک و یک‌کلیدی «ی» فارسی ↔ «ي» عربی برای Adobe Connect

&lt;p&gt;
  &lt;a href=&quot;https://github.com/alireza-apn/FAdobe/releases/latest&quot;&gt;
    &lt;img src=&quot;https://img.shields.io/github/v/release/alireza-apn/FAdobe?label=Release&amp;color=2563eb&amp;style=for-the-badge&quot; alt=&quot;Latest Release&quot; /&gt;
  &lt;/a&gt;
  &lt;a href=&quot;https://github.com/alireza-apn/FAdobe/actions/workflows/release.yml&quot;&gt;
    &lt;img src=&quot;https://img.shields.io/github/actions/workflow/status/alireza-apn/FAdobe/release.yml?label=Build&amp;style=for-the-badge&quot; alt=&quot;Build Status&quot; /&gt;
  &lt;/a&gt;
  &lt;img src=&quot;https://img.shields.io/badge/Language-C%20%7C%20Kotlin-0ea5e9?style=for-the-badge&quot; alt=&quot;C and Kotlin&quot; /&gt;
  &lt;img src=&quot;https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20Android-16a34a?style=for-the-badge&quot; alt=&quot;Platforms&quot; /&gt;
  &lt;img src=&quot;https://img.shields.io/badge/License-MIT-f59e0b?style=for-the-badge&quot; alt=&quot;MIT License&quot; /&gt;
&lt;/p&gt;

&lt;p&gt;
  &lt;a href=&quot;#features&quot;&gt;Features&lt;/a&gt; •
  &lt;a href=&quot;#platforms&quot;&gt;Platforms&lt;/a&gt; •
  &lt;a href=&quot;#installation&quot;&gt;Installation&lt;/a&gt; •
  &lt;a href=&quot;#build-from-source&quot;&gt;Build from Source&lt;/a&gt; •
  &lt;a href=&quot;#structure&quot;&gt;Project Structure&lt;/a&gt;
&lt;/p&gt;

&lt;/div&gt;

&lt;div dir=&quot;rtl&quot;&gt;

## مشکل چیست و FAdobe چه کاری انجام می‌دهد؟

در نسخه‌ی کلاسیک **Adobe Connect**، حرف فارسی **«ی»** (`U+06CC`) در بسیاری از فونت‌ها و محیط‌های چت به‌صورت جدا یا به‌هم‌ریخته نمایش داده می‌شود. **FAdobe** با کد بومی (Native C) روی دسکتاپ و اپلیکیشن سبک اندروید، متن انتخاب‌شده را به‌صورت دوطرفه تبدیل می‌کند:

- اگر متن شامل **«ی» فارسی** (`U+06CC`) باشد ← همه به **«ي» عربی** (`U+064A`) تبدیل می‌شوند.
- اگر متن فقط شامل **«ي» عربی** (`U+064A`) باشد ← همه به **«ی» فارسی** (`U+06CC`) برگردانده می‌شوند.
- اگر هیچ‌کدام وجود نداشته باشد ← **هیچ تغییری در متن و کلیپ‌بورد ایجاد نمی‌شود.**

> **نمونه واقعی:** `کلاس برنامه‌نویسی و ریاضی` ⇄ `کلاس برنامه‌نويسي و رياضي`

&lt;a id=&quot;features&quot;&gt;&lt;/a&gt;
## ویژگی‌ها

- **فوق‌سبک و بومی (Native C):** بازنویسی کامل ویندوز و لینوکس با زبان C — بدون نیاز به Python، AutoHotkey یا هیچ Runtime سنگینی.
- **آیکون اختصاصی یکپارچه:** تمامی نسخه‌ها (ویندوز، لینوکس و اندروید) با آیکون واحد در سایزهای استاندارد عرضه می‌شوند.
- **مدیریت آسان در اندروید:** اپ مستقل **FAdobe** در لیست برنامه‌ها نمایش داده می‌شود و می‌توانید با یک کلید (Switch) گزینه **«تبدیل ی / ي»** را در منوی انتخاب متن فعال یا غیرفعال کنید.
- **محافظت کامل از کلیپ‌بورد:** پشتیبان‌گیری خودکار و بازگرداندن محتوای قبلی کلیپ‌بورد پس از جایگذاری.
- **آیکون System Tray در ویندوز:** اجرای بدون پنجره کنسول با قابلیت فعال/غیرفعال‌سازی موقت و خروج از طریق کلیک راست روی آیکون کنار ساعت.

&lt;a id=&quot;platforms&quot;&gt;&lt;/a&gt;
## مقایسه نسخه‌ها

| پلتفرم | فایل خروجی | تکنولوژی | میانبر / فراخوانی | وابستگی جانبی |
| :--- | :--- | :--- | :--- | :--- |
| **Windows** | `fadobe-windows.exe` | Win32 API (C) | &lt;kbd&gt;Ctrl&lt;/kbd&gt;+&lt;kbd&gt;Shift&lt;/kbd&gt;+&lt;kbd&gt;X&lt;/kbd&gt; | ندارد (کاملاً مستقل) |
| **Linux** | `fadobe-linux-x86_64` | Portable C11 | تعریف میانبر سیستمی | X11: `xclip` و `xdotool` · Wayland: `wl-clipboard` (و اختیاری `wtype`) |
| **Android** | `fadobe-android.apk` | Kotlin (Pure Android SDK) | منوی انتخاب متن ← **تبدیل ی / ي** | ندارد (اندروید ۶.۰ / API 23 به بالا) |

&lt;a id=&quot;installation&quot;&gt;&lt;/a&gt;
## نصب و راه‌اندازی

### ۱. ویندوز (فایل مستقل `fadobe-windows.exe`)

1. فایل `fadobe-windows.exe` را از [صفحه Releases](https://www.google.com/search?q=https%3A%2F%2Fgithub.com%2Falireza-apn%2FFAdobe%2Freleases%2Flatest) دانلود و اجرا کنید.
2. آیکون **FAdobe** در نوار کنار ساعت (System Tray) ظاهر می‌شود.
3. متن را داخل Adobe Connect انتخاب کنید و کلیدهای &lt;kbd&gt;Ctrl&lt;/kbd&gt;+&lt;kbd&gt;Shift&lt;/kbd&gt;+&lt;kbd&gt;X&lt;/kbd&gt; را فشار دهید.
4. با **کلیک راست** روی آیکون کنار ساعت می‌توانید برنامه را موقتاً غیرفعال یا کاملاً ببندید (دوبار کلیک چپ نیز وضعیت را تغییر می‌دهد).

### ۲. لینوکس (باینری مستقل `fadobe-linux-x86_64`)

ابزارهای مورد نیاز جلسه گرافیکی خود را نصب کنید:

&lt;/div&gt;

&lt;div dir=&quot;ltr&quot;&gt;

```bash
# Debian / Ubuntu (Wayland)
sudo apt install wl-clipboard wtype

# Fedora (Wayland)
sudo dnf install wl-clipboard wtype

# Debian / Ubuntu (X11)
sudo apt install xclip xdotool

# Fedora (X11)
sudo dnf install xclip xdotool
```

&lt;/div&gt;

&lt;div dir=&quot;rtl&quot;&gt;

فایل `fadobe-linux-x86_64` را از [صفحه Releases](https://www.google.com/search?q=https%3A%2F%2Fgithub.com%2Falireza-apn%2FFAdobe%2Freleases%2Flatest) دانلود کنید، دسترسی اجرا بدهید و به میانبر سفارشی &lt;kbd&gt;Ctrl&lt;/kbd&gt;+&lt;kbd&gt;Shift&lt;/kbd&gt;+&lt;kbd&gt;X&lt;/kbd&gt; در تنظیمات کیبورد سیستم متصل نمایید:

&lt;/div&gt;

&lt;div dir=&quot;ltr&quot;&gt;

```bash
chmod +x fadobe-linux-x86_64
```

&lt;/div&gt;

&lt;div dir=&quot;rtl&quot;&gt;

### ۳. اندروید (`fadobe-android.apk`)

1. فایل `fadobe-android.apk` را از [صفحه Releases](https://www.google.com/search?q=https%3A%2F%2Fgithub.com%2Falireza-apn%2FFAdobe%2Freleases%2Flatest) دانلود و نصب کنید.
2. برنامه **FAdobe** را از لیست برنامه‌ها باز کنید و مطمئن شوید کلید **«نمایش در منوی انتخاب متن»** روی حالت فعال است.
3. در Adobe Connect یا هر کادر قابل ویرایش، متن را انتخاب کنید، سه‌نقطه (`⋮`) را بزنید و گزینه **«تبدیل ی / ي»** را لمس کنید.

&lt;a id=&quot;build-from-source&quot;&gt;&lt;/a&gt;
## کامپایل از سورس

**ویندوز (MinGW-w64):**

&lt;/div&gt;

&lt;div dir=&quot;ltr&quot;&gt;

```bash
cd windows
windres resource.rc -O coff -o resource.o
gcc -O2 -Wall -Wextra -mwindows -municode -o fadobe-windows.exe fadobe.c resource.o
```

&lt;/div&gt;

&lt;div dir=&quot;rtl&quot;&gt;

**لینوکس (GCC):**

&lt;/div&gt;

&lt;div dir=&quot;ltr&quot;&gt;

```bash
gcc -O2 -Wall -Wextra -o fadobe-linux-x86_64 linux/fadobe_linux.c
strip fadobe-linux-x86_64
```

&lt;/div&gt;

&lt;div dir=&quot;rtl&quot;&gt;

**اندروید (Gradle):**

&lt;/div&gt;

&lt;div dir=&quot;ltr&quot;&gt;

```bash
cd android
gradle assembleRelease
```

&lt;/div&gt;

&lt;div dir=&quot;rtl&quot;&gt;

&lt;a id=&quot;structure&quot;&gt;&lt;/a&gt;
## ساختار پروژه

&lt;/div&gt;

&lt;div dir=&quot;ltr&quot;&gt;

```text
FAdobe/
├── .github/workflows/release.yml        # بیلد و انتشار خودکار Windows, Linux و Android
├── assets/
│   └── icon.png                         # آیکون اصلی (512×512)
├── android/                             # اپ اندروید (FAdobe + کلید فعال/غیرفعال)
│   ├── app/src/main/
│   │   ├── AndroidManifest.xml
│   │   ├── java/com/fadobe/yeh/
│   │   │   ├── MainActivity.kt          # صفحه اصلی و Switch فعال‌سازی
│   │   │   └── ConvertYehActivity.kt    # اکشن PROCESS_TEXT تبدیل ی / ي
│   │   └── res/
│   │       ├── mipmap-*/                # آیکون‌های استاندارد و دایره‌ای (48 تا 192)
│   │       └── values/strings.xml
│   ├── app/build.gradle.kts
│   ├── app/proguard-rules.pro
│   └── settings.gradle.kts
├── linux/
│   ├── fadobe_linux.c                   # نسخه بومی لینوکس (C11)
│   ├── fadobe.desktop                   # فایل دسکتاپ لینوکس
│   ├── fadobe.png                       # آیکون 256×256
│   └── icons/                           # آیکون‌های 48, 128, 256, 512
├── windows/
│   ├── fadobe.c                         # نسخه بومی ویندوز (Win32 C + Tray Icon)
│   ├── fadobe.ico                       # آیکون چندسایزی (16 تا 256)
│   └── resource.rc                      # فایل منابع و اطلاعات نسخه exe
└── README.md
```

&lt;/div&gt;

&lt;div dir=&quot;rtl&quot;&gt;

## مجوز انتشار

این پروژه تحت مجوز **MIT** منتشر شده است. اگر **FAdobe** برای شما مفید بود، با دادن ⭐ به ریپازیتوری در [alireza-apn/FAdobe](https://www.google.com/search?q=https%3A%2F%2Fgithub.com%2Falireza-apn%2FFAdobe) از پروژه حمایت کنید.

&lt;/div&gt;
