# PS4 GitHub Client (Starter)

قالب مبدئي لبناء تطبيق **GitHub** لأجهزة **PS4 المعدّلة (Jailbroken / GoldHEN)** بصيغة `.pkg` باستخدام **OpenOrbis PS4 Toolchain** و**Piglet (OpenGL ES 2.0)** عبر **GitHub Actions**.

## الرفع من Termux إلى مستودعك (`20091211mn/ps4-github-`)

1. انقل ملف `ps4-github-starter.zip` إلى مجلد التنزيلات في هاتفك.
2. افتح **Termux** ونفّذ الأوامر التالية:

```bash
termux-setup-storage
mkdir -p ~/ps4-github- && cd ~/ps4-github-
unzip ~/storage/downloads/ps4-github-starter.zip
git init -b main
git add .
git commit -m "Initial PS4 GitHub starter"
git remote add origin https://github.com/20091211mn/ps4-github-.git
git push -u origin main
```

3. بعد الرفع، افتح تبويب **Actions** في مستودعك على GitHub؛ سيبدأ بناء ملف `GitHub-PS4.pkg` تلقائياً ويرفعه في **Releases**.
