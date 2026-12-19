<div align="center">

<img src="assets/icon.png" alt="FAdobe Icon" width="128" height="128" />

# FAdobe

### تبدیل هوشمند، فوق‌سبک و یک‌کلیدی «ی» فارسی ↔ «ي» عربی برای Adobe Connect

<p>
  <a href="https://github.com/alireza-apn/FAdobe/releases/latest">
    <img src="https://img.shields.io/github/v/release/alireza-apn/FAdobe?label=%D9%86%D8%B3%D8%AE%D9%87&color=2563eb&style=for-the-badge" alt="Latest Release" />
  </a>
  <a href="https://github.com/alireza-apn/FAdobe/actions/workflows/release.yml">
    <img src="https://img.shields.io/github/actions/workflow/status/alireza-apn/FAdobe/release.yml?label=%D8%A8%DB%8C%D9%84%D8%AF&style=for-the-badge" alt="Build Status" />
  </a>
  <img src="https://img.shields.io/badge/%D8%B2%D8%A8%D8%A7%D9%86-C%20%7C%20Kotlin-0ea5e9?style=for-the-badge" alt="C and Kotlin" />
  <img src="https://img.shields.io/badge/%D9%BE%D9%84%D8%AA%D9%81%D8%B1%D9%85-Windows%20%7C%20Linux%20%7C%20Android-16a34a?style=for-the-badge" alt="Platforms" />
  <img src="https://img.shields.io/badge/%D9%85%D8%AC%D9%88%D8%B2-MIT-f59e0b?style=for-the-badge" alt="MIT License" />
</p>

<p>
  <a href="#ویژگی‌ها">ویژگی‌ها</a> •
  <a href="#مقایسه-نسخه‌ها">مقایسه نسخه‌ها</a> •
  <a href="#نصب-و-راه‌اندازی">نصب و راه‌اندازی</a> •
  <a href="#کامپایل-از-سورس">کامپایل از سورس</a> •
  <a href="#ساختار-پروژه">ساختار پروژه</a>
</p>

</div>

<div dir="rtl">

## مشکل چیست و FAdobe چه کاری انجام می‌دهد؟

در نسخه‌ی کلاسیک **Adobe Connect**، حرف فارسی **«ی»** (`U+06CC`) در بسیاری از فونت‌ها و محیط‌های چت به‌صورت جدا یا به‌هم‌ریخته نمایش داده می‌شود. **FAdobe** با کد بومی (Native C) روی دسکتاپ و اپلیکیشن سبک اندروید، متن انتخاب‌شده را به‌صورت دوطرفه تبدیل می‌کند:

- اگر متن شامل **«ی» فارسی** (`U+06CC`) باشد ← همه به **«ي» عربی** (`U+064A`) تبدیل می‌شوند.
- اگر متن فقط شامل **«ي» عربی** (`U+064A`) باشد ← همه به **«ی» فارسی** (`U+06CC`) برگردانده می‌شوند.
- اگر هیچ‌کدام وجود نداشته باشد ← **هیچ تغییری در متن و کلیپ‌بورد ایجاد نمی‌شود.**

> **نمونه واقعی:** `کلاس برنامه‌نویسی و ریاضی` ⇄ `کلاس برنامه‌نويسي و رياضي`

## ویژگی‌ها

- **فوق‌سبک و بومی (Native C):** بازنویسی کامل ویندوز و لینوکس با زبان C — بدون نیاز به Python، AutoHotkey یا هیچ Runtime سنگینی.
- **آیکون اختصاصی یکپارچه:** تمامی نسخه‌ها (ویندوز، لینوکس و اندروید) با آیکون واحد در سایزهای استاندارد عرضه می‌شوند.
- **مدیریت آسان در اندروید:** اپ مستقل **FAdobe** در لیست برنامه‌ها نمایش داده می‌شود و می‌توانید با یک کلید (Switch) گزینه **«تبدیل ی / ي»** را در منوی انتخاب متن فعال یا غیرفعال کنید.
- **محافظت کامل از کلیپ‌بورد:** پشتیبان‌گیری خودکار و بازگرداندن محتوای قبلی کلیپ‌بورد پس از جایگذاری.
- **آیکون System Tray در ویندوز:** اجرای بدون پنجره کنسول با قابلیت فعال/غیرفعال‌سازی موقت و خروج از طریق کلیک راست روی آیکون کنار ساعت.

## مقایسه نسخه‌ها

| پلتفرم | فایل خروجی | تکنولوژی | میانبر / فراخوانی | وابستگی جانبی |
| :--- | :--- | :--- | :--- | :--- |
| **Windows** | `fadobe-windows.exe` | Win32 API (C) | <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>X</kbd> | ندارد (کاملاً مستقل) |
| **Linux** | `fadobe-linux-x86_64` | Portable C11 | تعریف میانبر سیستمی | X11: `xclip` و `xdotool` · Wayland: `wl-clipboard` (و اختیاری `wtype`) |
| **Android** | `fadobe-android.apk` | Kotlin (Pure Android SDK) | منوی انتخاب متن ← **تبدیل ی / ي** | ندارد (اندروید ۶.۰ / API 23 به بالا) |

## نصب و راه‌اندازی

### ۱. ویندوز (فایل مستقل `fadobe-windows.exe`)

1. فایل `fadobe-windows.exe` را از [صفحه Releases](https://github.com/alireza-apn/FAdobe/releases/latest) دانلود و اجرا کنید.
2. آیکون **FAdobe** در نوار کنار ساعت (System Tray) ظاهر می‌شود.
3. متن را داخل Adobe Connect انتخاب کنید و کلیدهای <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>X</kbd> را فشار دهید.
4. با **کلیک راست** روی آیکون کنار ساعت می‌توانید برنامه را موقتاً غیرفعال یا کاملاً ببندید (دوبار کلیک چپ نیز وضعیت را تغییر می‌دهد).

### ۲. لینوکس (باینری مستقل `fadobe-linux-x86_64`)

ابزارهای مورد نیاز جلسه گرافیکی خود را نصب کنید:

</div>

<div dir="ltr">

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

</div>

<div dir="rtl">

فایل `fadobe-linux-x86_64` را از [صفحه Releases](https://github.com/alireza-apn/FAdobe/releases/latest) دانلود کنید، دسترسی اجرا بدهید و به میانبر سفارشی <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>X</kbd> در تنظیمات کیبورد سیستم متصل نمایید:

</div>

<div dir="ltr">

```bash
chmod +x fadobe-linux-x86_64
```

</div>

<div dir="rtl">

### ۳. اندروید (`fadobe-android.apk`)

1. فایل `fadobe-android.apk` را از [صفحه Releases](https://github.com/alireza-apn/FAdobe/releases/latest) دانلود و نصب کنید.
2. برنامه **FAdobe** را از لیست برنامه‌ها باز کنید و مطمئن شوید کلید **«نمایش در منوی انتخاب متن»** روی حالت فعال است.
3. در Adobe Connect یا هر کادر قابل ویرایش، متن را انتخاب کنید، سه‌نقطه (`⋮`) را بزنید و گزینه **«تبدیل ی / ي»** را لمس کنید.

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
gcc -O2 -Wall -Wextra -o fadobe-linux-x86_64 linux/fadobe_linux.c
strip fadobe-linux-x86_64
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

## ساختار پروژه

</div>

<div dir="ltr">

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

</div>

<div dir="rtl">

## مجوز انتشار

این پروژه تحت مجوز **MIT** منتشر شده است. اگر **FAdobe** برای شما مفید بود، با دادن ⭐ به ریپازیتوری در [alireza-apn/FAdobe](https://github.com/alireza-apn/FAdobe) از پروژه حمایت کنید.

</div>
