<div align="center">

<img src="assets/icon.png" alt="FAdobe Icon" width="128" height="128" />

# FAdobe

### تبدیل هوشمند، فوق‌سبک و یک‌کلیدی «ی» فارسی ↔ «ي» عربی برای Adobe Connect

<p>
  <a href="https://github.com/alireza-apn/FAdobe/releases/latest">
    <img src="https://img.shields.io/github/v/release/alireza-apn/FAdobe?label=Release&color=2563eb&style=for-the-badge" alt="Latest Release" />
  </a>
  <a href="https://github.com/alireza-apn/FAdobe/actions/workflows/release.yml">
    <img src="https://img.shields.io/github/actions/workflow/status/alireza-apn/FAdobe/release.yml?label=Build&style=for-the-badge" alt="Build Status" />
  </a>
  <img src="https://img.shields.io/badge/Language-C%20%7C%20Kotlin-0ea5e9?style=for-the-badge" alt="C and Kotlin" />
  <img src="https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20Android-16a34a?style=for-the-badge" alt="Platforms" />
  <img src="https://img.shields.io/badge/License-MIT-f59e0b?style=for-the-badge" alt="MIT License" />
</p>

<p>
  <a href="#features">Features</a> •
  <a href="#platforms">Platforms</a> •
  <a href="#installation">Installation</a> •
  <a href="#build-from-source">Build from Source</a> •
  <a href="#structure">Project Structure</a>
</p>

</div>

<div dir="rtl">

## مشکل چیست و FAdobe چه کاری انجام می‌دهد؟

در نسخه‌ی کلاسیک **Adobe Connect**، حرف فارسی **«ی»** (`U+06CC`) در بسیاری از فونت‌ها و محیط‌های چت به‌صورت جدا یا به‌هم‌ریخته نمایش داده می‌شود. **FAdobe** با کد بومی (Native C) روی دسکتاپ و اپلیکیشن سبک اندروید، متن انتخاب‌شده را به‌صورت دوطرفه تبدیل می‌کند:

- اگر متن شامل **«ی» فارسی** (`U+06CC`) باشد ← همه به **«ي» عربی** (`U+064A`) تبدیل می‌شوند.
- اگر متن فقط شامل **«ي» عربی** (`U+064A`) باشد ← همه به **«ی» فارسی** (`U+06CC`) برگردانده می‌شوند.
- اگر هیچ‌کدام وجود نداشته باشد ← **هیچ تغییری در متن و کلیپ‌بورد ایجاد نمی‌شود.**

> **نمونه واقعی:** `کلاس برنامه‌نویسی و ریاضی` ⇄ `کلاس برنامه‌نويسي و رياضي`

<a id="features"></a>
## ویژگی‌ها

- **فوق‌سبک و بومی (Native C):** بازنویسی کامل ویندوز و لینوکس با زبان C — بدون نیاز به Python، AutoHotkey یا هیچ Runtime سنگینی.
- **پشتیبانی واقعی از کیبورد فارسی و انگلیسی در ویندوز:** استفاده از Low-Level Keyboard Hook (`WH_KEYBOARD_LL`) و کد اسکن سخت‌افزاری برای عملکرد بی‌نقص `Ctrl+Shift+X` همراه با آیکون System Tray.
- **نصب و راه‌اندازی خودکار در لینوکس:** پشتیبانی کامل از **KDE Plasma (5 و 6)**، **GNOME** و **XFCE** روی هر دو جلسه **Wayland** و **X11** با ثبت خودکار میانبر `Ctrl+Shift+X` و پشتیبانی از `ydotool` برای Paste خودکار روی Wayland.
- **مدیریت آسان در اندروید:** اپ مستقل **FAdobe** در لیست برنامه‌ها با کلید فعال/غیرفعال‌سازی و راهنمای فعال‌سازی در منوی انتخاب متن (`Manage apps`).
- **آیکون اختصاصی یکپارچه:** تمامی نسخه‌ها (ویندوز، لینوکس و اندروید) با آیکون واحد در سایزهای استاندارد عرضه می‌شوند.

<a id="platforms"></a>
## مقایسه نسخه‌ها

| پلتفرم | فایل خروجی | تکنولوژی | میانبر / فراخوانی | وابستگی جانبی |
| :--- | :--- | :--- | :--- | :--- |
| **Windows** | `fadobe-windows.exe` | Win32 API (C) | <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>X</kbd> | ندارد (کاملاً مستقل) |
| **Linux** | `fadobe-linux-x86_64.tar.gz` یا `fadobe-linux-amd64.deb` | Portable C11 | ثبت خودکار <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>X</kbd> | Wayland: `wl-clipboard` و `ydotool` · X11: `xclip` و `xdotool` (نصب خودکار در `install.sh`) |
| **Android** | `fadobe-android.apk` | Kotlin (Pure Android SDK) | منوی انتخاب متن ← **تبدیل ی / ي** | ندارد (اندروید ۶.۰ / API 23 به بالا) |

<a id="installation"></a>
## نصب و راه‌اندازی

### ۱. ویندوز (`fadobe-windows.exe`)

1. فایل `fadobe-windows.exe` را از [صفحه Releases](https://github.com/alireza-apn/FAdobe/releases/latest) دانلود و اجرا کنید.
2. آیکون **FAdobe** در نوار کنار ساعت (System Tray) ظاهر می‌شود.
3. متن را داخل Adobe Connect انتخاب کنید و کلیدهای <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>X</kbd> را فشار دهید (روی هر دو کیبورد فارسی و انگلیسی کار می‌کند).
4. با **کلیک راست** روی آیکون کنار ساعت می‌توانید متن کلیپ‌بورد را مستقیم تبدیل کنید، برنامه را موقتاً غیرفعال نمایید یا از آن خارج شوید.

### ۲. لینوکس (KDE Plasma / GNOME / XFCE — Wayland و X11)

**روش پیشنهادی (نصب خودکار همه پیش‌نیازها + Paste خودکار Wayland + ثبت میانبر `Ctrl+Shift+X`):**

فایل `fadobe-linux-x86_64.tar.gz` را از [صفحه Releases](https://github.com/alireza-apn/FAdobe/releases/latest) دانلود کرده و اجرا کنید:

</div>

<div dir="ltr">

```bash
tar -xzf fadobe-linux-x86_64.tar.gz
cd fadobe-linux-bundle
./install.sh
```

</div>

<div dir="rtl">

> **نکته برای Wayland (KDE Plasma / GNOME):** اسکریپت `install.sh` بسته `ydotool` و دسترسی `/dev/uinput` را به‌صورت خودکار تنظیم می‌کند تا جایگذاری (Paste) خودکار انجام شود. در صورت فعال نشدن فوری Paste خودکار، یک بار از حساب کاربری Logout و دوباره Login کنید تا عضویت در گروه `input` اعمال شود.

**روش جایگزین برای اوبونتو / دبیان / کوبونتو (`.deb`):**

</div>

<div dir="ltr">

```bash
sudo apt install ./fadobe-linux-amd64.deb
fadobe --setup
```

</div>

<div dir="rtl">

### ۳. اندروید (`fadobe-android.apk`)

1. فایل `fadobe-android.apk` را از [صفحه Releases](https://github.com/alireza-apn/FAdobe/releases/latest) دانلود و نصب کنید.
2. برنامه **FAdobe** را از لیست برنامه‌ها باز کنید و مطمئن شوید کلید **«نمایش در منوی انتخاب متن»** روی حالت فعال است.
3. در Adobe Connect یا هر کادر قابل ویرایش، متن را انتخاب کنید، سه‌نقطه (`⋮`) را بزنید و گزینه **«تبدیل ی / ي»** را لمس کنید.
4. در برخی گوشی‌ها (مثل رابط کاربری One UI سامسونگ)، لازم است یک‌بار در همان منوی سه‌نقطه (`⋮`) وارد **Manage apps** شوید و تیک **FAdobe** را فعال نمایید.

<a id="build-from-source"></a>
## کامپایل از سورس

**ویندوز (MinGW-w64):**

</div>

<div dir="ltr">

```bash
cd windows
windres resource.rc -O coff -o resource.o
gcc -O2 -Wall -Wextra -mwindows -municode -o fadobe-windows.exe fadobe.c resource.o
```

</div>

<div dir="rtl">

**لینوکس (GCC):**

</div>

<div dir="ltr">

```bash
gcc -O2 -Wall -Wextra -Werror -o fadobe linux/fadobe_linux.c
strip fadobe
```

</div>

<div dir="rtl">

**اندروید (Gradle):**

</div>

<div dir="ltr">

```bash
cd android
gradle assembleRelease
```

</div>

<div dir="rtl">

<a id="structure"></a>
## ساختار پروژه

</div>

<div dir="ltr">

```text
FAdobe/
├── .github/workflows/release.yml        # بیلد و انتشار خودکار Windows, Linux (.deb + tar.gz) و Android
├── assets/
│   └── icon.png                         # آیکون اصلی (512×512)
├── android/                             # اپ اندروید (FAdobe + کلید فعال/غیرفعال + راهنمای Manage apps)
│   ├── app/src/main/
│   │   ├── AndroidManifest.xml
│   │   ├── java/com/fadobe/yeh/
│   │   │   ├── MainActivity.kt
│   │   │   └── ConvertYehActivity.kt
│   │   └── res/
│   │       ├── mipmap-*/                # آیکون‌های استاندارد و دایره‌ای (48 تا 192)
│   │       └── values/strings.xml
│   ├── app/build.gradle.kts
│   ├── app/proguard-rules.pro
│   └── settings.gradle.kts
├── linux/
│   ├── fadobe_linux.c                   # نسخه بومی لینوکس (KDE Plasma / GNOME / XFCE — Wayland & X11)
│   ├── install.sh                       # نصاب خودکار همگانی لینوکس
│   ├── fadobe.desktop                   # لانچر دسکتاپ
│   ├── fadobe.png                       # آیکون 256×256
│   └── icons/                           # آیکون‌های 48, 128, 256, 512
├── windows/
│   ├── fadobe.c                         # نسخه بومی ویندوز (Win32 C + WH_KEYBOARD_LL + Tray Icon)
│   ├── fadobe.ico                       # آیکون چندسایزی (16 تا 256)
│   └── resource.rc                      # فایل منابع و اطلاعات نسخه exe
└── README.md
```

</div>

<div dir="rtl">

## مجوز انتشار

این پروژه تحت مجوز **MIT** منتشر شده است.

<div align="center">

<p dir="ltr"><strong>Developed with 🤍 by Alireza_apn</strong></p>

<p dir="rtl">اگر <strong>FAdobe</strong> برای شما مفید بود، با دادن ⭐ به ریپازیتوری در <a href="https://github.com/alireza-apn/FAdobe">alireza-apn/FAdobe</a> از پروژه حمایت کنید.</p>

</div>

</div>
