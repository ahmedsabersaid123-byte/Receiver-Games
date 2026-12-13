# BUILD_GUIDE
## ما يُبنى فعليًا اليوم (على الكمبيوتر)
```
make test        # أو: sh tools/run_tests.sh   (يحتاج gcc)
```
يبني نوى Snake/Tetris/Launcher/IR-learning ويشغّل 75k+ فحص تحت ASan/UBSan.
## ما لا يمكن بناؤه الآن
- **Cross-compile لـ C-SKY:** لا يوجد toolchain في بيئة العمل ولا إنترنت. `make target CROSS=...` موجود كقالب غير مُجرَّب.
- **صورة Firmware:** غير ممكنة (انظر COMPATIBILITY.md).
- **hal_target:** غير منفّذ لأن واجهات العرض/IR غير معروفة.
## تحليل الصورة الأصلية (للقراءة فقط)
`python3 tools/verify_firmware.py <MST-999...bin>` و `tools/analyze_firmware.py`.
