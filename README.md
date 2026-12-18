<div align="center">

# FAdobe

### تبدیل هوشمند و یک‌کلیدی «ی» فارسی ↔ «ي» عربی برای Adobe Connect

<p>
  <a href="https://github.com/alireza-apn/FAdobe/releases/latest">
    <img src="https://img.shields.io/github/v/release/alireza-apn/FAdobe?label=%D9%86%D8%B3%D8%AE%D9%87&color=2563eb&style=for-the-badge" alt="Latest Release" />
  </a>
  <a href="https://github.com/alireza-apn/FAdobe/actions/workflows/release.yml">
    <img src="https://img.shields.io/github/actions/workflow/status/alireza-apn/FAdobe/release.yml?label=%D8%A8%DB%8C%D9%84%D8%AF&style=for-the-badge" alt="Build Status" />
  </a>
  <a href="https://pypi.org/project/fadobe/">
    <img src="https://img.shields.io/pypi/v/fadobe?label=PyPI&color=16a34a&style=for-the-badge" alt="PyPI" />
  </a>
  <img src="https://img.shields.io/badge/%D9%BE%D9%84%D8%AA%D9%81%D8%B1%D9%85-Windows%20%7C%20Linux%20%7C%20Android-0ea5e9?style=for-the-badge" alt="Platforms" />
  <img src="https://img.shields.io/badge/%D9%85%D8%AC%D9%88%D8%B2-MIT-f59e0b?style=for-the-badge" alt="MIT License" />
</p>

<p>
  <a href="#ویژگی‌ها">ویژگی‌ها</a> •
  <a href="#مقایسه-نسخه‌ها">مقایسه نسخه‌ها</a> •
  <a href="#نصب-و-راه‌اندازی">نصب و راه‌اندازی</a> •
  <a href="#نحوه-عملکرد">نحوه عملکرد</a> •
  <a href="#عیب‌یابی">عیب‌یابی</a> •
  <a href="#ساختار-پروژه">ساختار پروژه</a>
</p>

</div>

---

<div dir="rtl">

## مشکل چیست و FAdobe چه کاری انجام می‌دهد؟

در نسخه‌ی کلاسیک **Adobe Connect**، حرف فارسی **«ی»** (`U+06CC`) در بسیاری از فونت‌ها و محیط‌های چت به شکل جدا یا به‌هم‌ریخته نمایش داده می‌شود. ابزار سبک و چندپلتفرمی **FAdobe** با یک میانبر کیبورد یا یک لمس ساده در اندروید، متن انتخاب‌شده را به‌صورت دوطرفه تبدیل می‌کند:

- اگر متن شامل **«ی» فارسی** (`U+06CC`) باشد ← همه به **«ي» عربی** (`U+064A`) تبدیل می‌شوند.
- اگر متن فقط شامل **«ي» عربی** (`U+064A`) باشد ← همه به **«ی» فارسی** (`U+06CC`) برگردانده می‌شوند.
- اگر هیچ‌کدام وجود نداشته باشد ← **هیچ تغییری در متن و کلیپ‌بورد ایجاد نمی‌شود.**

> **نمونه واقعی:** `کلاس برنامه‌نویسی و ریاضی` ⇄ `کلاس برنامه‌نويسي و رياضي`

---

## ویژگی‌ها

- ⚡ **سریع و بدون وابستگی سنگین:** اجرای سبک در پس‌زمینه یا به‌صورت تک‌اجرایی (`--once`)
- 🔄 **تبدیل هوشمند دوطرفه:** پشتیبانی هم‌زمان از `ی ↔ ي` بدون نیاز به تغییر تنظیمات
- 📋 **محافظت از کلیپ‌بورد:** پشتیبان‌گیری خودکار و بازگرداندن محتوای قبلی کلیپ‌بورد پس از جایگذاری
- 🛡️ **ایمن در برابر انتخاب خالی:** در صورت انتخاب‌نبودن متن، محتوای قبلی کلیپ‌بورد اشتباهی جایگذاری نمی‌شود
- 🌐 **پشتیبانی واقعی از همه محیط‌ها:** Windows، Linux (X11 و Wayland) و Android
- 🚀 **انتشار خودکار (CI/CD):** ساخت فایل اجرایی ویندوز، باینری لینوکس، پکیج پایتون و APK امضاشده‌ی اندروید از طریق GitHub Actions

---

## مقایسه نسخه‌ها

| پلتفرم | روش اجرا | میانبر / فراخوانی | وابستگی جانبی | بهترین انتخاب برای |
| :--- | :--- | :--- | :--- | :--- |
| **Python CLI** | `pip install fadobe` | <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>X</kbd> یا `--once` | روی Wayland: `wl-clipboard` (و اختیاری `wtype`) | کاربران پایتون روی ویندوز و لینوکس |
| **Windows** | فایل `fadobe-windows.exe` | <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>X</kbd> | ندارد (فایل مستقل AutoHotkey v2) | اجرای فوری بدون نصب پایتون |
| **Linux** | باینری `fadobe-linux-x86_64` | تعریف میانبر سیستمی | X11: `xclip` و `xdotool` · Wayland: `wl-clipboard` | اتصال به شورتکات سفارشی دسکتاپ |
| **Android** | فایل `fadobe-android.apk` | منوی شناور انتخاب متن ← **تبدیل ی / ي** | ندارد (اندروید ۶.۰ / API 23 به بالا) | اصلاح سریع متن داخل اپ موبایل |

---

## نصب و راه‌اندازی

### ۱. پکیج سراسری Python CLI (ویندوز و لینوکس)

نصب مستقیم از PyPI:

</div>

<div dir="ltr">

```bash
pip install fadobe
```

</div>

<div dir="rtl">

یا نصب مستقیم از گیت‌هاب بدون نیاز به کلون‌کردن ریپازیتوری:

</div>

<div dir="ltr">

```bash
pip install "git+https://github.com/alireza-apn/FAdobe.git#subdirectory=python-cli"
```

</div>

<div dir="rtl">

**دستورات پرکاربرد:**

</div>

<div dir="ltr">

```bash
# اجرای شنونده سراسری (Windows و Linux X11)
fadobe

# استفاده از میانبر دلخواه
fadobe --hotkey "<ctrl>+<alt>+y"

# تبدیل تک‌باره متن انتخاب‌شده (پیشنهادی برای میانبرهای Wayland)
fadobe --once

# تبدیل مستقیم متن داخل کلیپ‌بورد
fadobe --clipboard

# نمایش نسخه نصب‌شده
fadobe --version
```

</div>

<div dir="rtl">

> **نکته:** در لینوکس **Wayland**، سیستم اجازه شنود سراسری کیبورد در پس‌زمینه را نمی‌دهد؛ کافی است دستور `fadobe --once` را به میانبر <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>X</kbd> در تنظیمات کیبورد دسکتاپ خود متصل کنید.

---

### ۲. ویندوز (نسخه مستقل AutoHotkey v2)

1. فایل `fadobe-windows.exe` را از [صفحه Releases](https://github.com/alireza-apn/FAdobe/releases/latest) دانلود کنید (یا اسکریپت `windows/fadobe.ahk` را با AutoHotkey v2 اجرا نمایید).
2. برنامه به‌صورت تک‌نمونه‌ای (`#SingleInstance Force`) در پس‌زمینه اجرا می‌شود.
3. داخل Adobe Connect متن را انتخاب کنید و کلیدهای <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>X</kbd> را فشار دهید.

---

### ۳. لینوکس (باینری مستقل X11 / Wayland)

ابتدا ابزارهای سیستمی مورد نیاز جلسه گرافیکی خود را نصب کنید:

</div>

<div dir="ltr">

```bash
# Debian / Ubuntu (Wayland)
sudo apt install wl-clipboard wtype

# Fedora / DNF (Wayland)
sudo dnf install wl-clipboard wtype

# Debian / Ubuntu (X11)
sudo apt install xclip xdotool

# Fedora / DNF (X11)
sudo dnf install xclip xdotool
```

</div>

<div dir="rtl">

سپس فایل `fadobe-linux-x86_64` را از [صفحه Releases](https://github.com/alireza-apn/FAdobe/releases/latest) دانلود کرده، دسترسی اجرا بدهید و آن را به یک Custom Shortcut (مثل <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>X</kbd>) متصل کنید:

</div>

<div dir="ltr">

```bash
chmod +x fadobe-linux-x86_64
```

</div>

<div dir="rtl">

---

### ۴. اندروید

1. فایل `fadobe-android.apk` را از [صفحه Releases](https://github.com/alireza-apn/FAdobe/releases/latest) دانلود و نصب کنید.
2. در Adobe Connect یا هر اپلیکیشن دیگر، متن را در کادر قابل ویرایش انتخاب (Select) کنید.
3. از منوی شناور انتخاب متن (سه نقطه `⋮`) گزینه **«تبدیل ی / ي»** را بزنید.

---

## نحوه عملکرد

| مرحله | اتفاقی که می‌افتد |
| :---: | :--- |
| **۱** | ذخیره نسخه پشتیبان از محتوای فعلی کلیپ‌بورد |
| **۲** | دریافت متن انتخاب‌شده (پاک‌سازی کلیپ‌بورد و `Ctrl+C` یا خواندن `primary selection` در لینوکس) |
| **۳** | تشخیص هوشمند جهت تبدیل: `U+06CC` («ی») ↔ `U+064A` («ي») |
| **۴** | جایگذاری فقط در صورت تغییر واقعی متن؛ در غیر این صورت خروج بی‌صدا |
| **۵** | بازگرداندن خودکار محتوای قبلی کلیپ‌بورد |

---

## عیب‌یابی

<details>
<summary><b>در لینوکس Wayland متن تبدیل می‌شود اما خودکار Paste نمی‌شود</b></summary>

بسته `wtype` نصب نیست یا کامپازیتور از آن پشتیبانی نمی‌کند. در این حالت متن تبدیل‌شده در کلیپ‌بورد قرار گرفته است؛ می‌توانید با <kbd>Ctrl</kbd>+<kbd>V</kbd> آن را جایگذاری کنید یا `wtype` را نصب نمایید.

</details>

<details>
<summary><b>در ویندوز هنگام فشار دادن Ctrl+Shift+X فقط پنجره DevTools یا Paste ساده باز می‌شود</b></summary>

نسخه جدید `fadobe.ahk` با `KeyWait` منتظر رهاشدن کلیدهای `Shift` و `x` می‌ماند تا تداخل میانبر رخ ندهد. مطمئن شوید آخرین نسخه `fadobe-windows.exe` را اجرا کرده‌اید.

</details>

<details>
<summary><b>در اندروید گزینه «تبدیل ی / ي» در منوی انتخاب متن دیده نمی‌شود</b></summary>

این قابلیت بر پایه `ACTION_PROCESS_TEXT` است که روی اندروید ۶.۰ (API 23) به بالا فعال است و برای کادرهای **قابل ویرایش** نمایش داده می‌شود. پس از انتخاب متن، منوی سه‌نقطه (`⋮`) کنار Copy/Paste را بررسی کنید.

</details>

<details>
<summary><b>در ویندوز خطای اجرای هم‌زمان یا آنتی‌ویروس می‌گیرم</b></summary>

اسکریپت ویندوز با `#SingleInstance Force` فقط یک نمونه فعال نگه می‌دارد. چون فایل `.exe` از طریق `Ahk2Exe` بسته‌بندی شده، ممکن است برخی آنتی‌ویروس‌ها به‌صورت کاذب حساسیت نشان دهند؛ می‌توانید در صورت تمایل فایل منبع `windows/fadobe.ahk` را مستقیماً با AutoHotkey v2 اجرا کنید.

</details>

---

## ساختار پروژه

</div>

<div dir="ltr">

```text
FAdobe/
├── .github/workflows/release.yml        # ساخت و انتشار خودکار همه پلتفرم‌ها
├── android/                             # اپلیکیشن اندروید (PROCESS_TEXT)
│   ├── app/src/main/
│   │   ├── AndroidManifest.xml
│   │   └── java/com/fadobe/yeh/
│   │       └── ConvertYehActivity.kt
│   ├── app/build.gradle.kts
│   ├── app/proguard-rules.pro
│   └── settings.gradle.kts
├── linux/
│   └── fadobe_linux.py                  # نسخه مستقل X11 / Wayland
├── python-cli/
│   ├── pyproject.toml                   # تنظیمات پکیج PyPI
│   ├── README.md
│   └── src/fadobe/
│       ├── __init__.py
│       └── cli.py                       # CLI سراسری و شنونده میانبر
├── windows/
│   └── fadobe.ahk                       # اسکریپت AutoHotkey v2
└── README.md
```

</div>

<div dir="rtl">

---

## مشارکت و گزارش باگ

خوشحال می‌شوم اگر ایده‌ای برای بهبود پروژه دارید یا باگی پیدا کردید:

1. ریپازیتوری را **Fork** کنید.
2. یک شاخه جدید بسازید (`git checkout -b fix/your-change`).
3. تغییرات را ثبت کنید و یک **Pull Request** بفرستید.

برای گزارش باگ یا پیشنهاد ویژگی جدید نیز می‌توانید از [بخش Issues](https://github.com/alireza-apn/FAdobe/issues) استفاده کنید.

---

## مجوز انتشار

این پروژه تحت مجوز **MIT** منتشر شده است و استفاده، تغییر و توزیع آن آزاد است.

<div align="center">

ساخته‌شده با ❤️ برای تجربه‌ی خواناتر و راحت‌تر فارسی در Adobe Connect  
**اگر FAdobe براتون مفید بود، با دادن ⭐ به ریپازیتوری حمایت کنید!**

</div>

</div>
