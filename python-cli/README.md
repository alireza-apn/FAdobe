<div dir="rtl">

# FAdobe (Python Global CLI)

ابزار خط فرمان و شنونده سراسری میانبر برای تبدیل هوشمند **«ی» فارسی** (`U+06CC`) ↔ **«ي» عربی** (`U+064A`) در **Adobe Connect**.

## نصب

نصب سراسری از PyPI:

</div>

<div dir="ltr">

```bash
pip install fadobe
```

</div>

<div dir="rtl">

یا نصب مستقیم از گیت‌هاب:

</div>

<div dir="ltr">

```bash
pip install "git+https://github.com/alireza-apn/FAdobe.git#subdirectory=python-cli"
```

</div>

<div dir="rtl">

## نحوه استفاده

</div>

<div dir="ltr">

```bash
# شنونده سراسری پس‌زمینه (Windows و Linux X11)
fadobe

# تبدیل تک‌باره متن انتخاب‌شده (پیشنهادی برای میانبرهای Wayland)
fadobe --once

# تبدیل مستقیم محتوای کلیپ‌بورد
fadobe --clipboard

# نمایش نسخه
fadobe --version
```

</div>
