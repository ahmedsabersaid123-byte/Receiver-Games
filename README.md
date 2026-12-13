# رسيفر جيمز | Receiver Games

مشروع بحثي لتحويل رسيفر **Qmax MST-999 H2 Mini** المبني على **NationalChip GX6605S-NQ** إلى منصة ألعاب بسيطة تعمل على التلفزيون.

## الهدف الحالي

1. فحص الفيرموير الموجود وفهم بنيته دون تعديله.
2. جمع معلومات اللوحة والمداخل وطرق الإقلاع المتاحة.
3. التحقق من إمكانية تشغيل بيئة ألعاب على الجهاز قبل أي تغيير دائم.
4. تطوير ألعاب مناسبة لقدرات المعالج والذاكرة ووسائل التحكم المتاحة.

## قواعد السلامة

- لا ترفع ملف الفيرموير الأصلي إلى هذا المستودع.
- لا تنفذ أوامر تفليش أو مسح ذاكرة الفلاش أثناء مرحلة الفحص.
- لا توصل أو تلحم أسلاكًا على اللوحة وهي موصلة بالكهرباء.
- لا تفترض أن أطراف RS232 أو واجهة الشاشة الأمامية معروفة قبل التحقق من ترتيبها ومستويات الجهد.
- احتفظ بنسخة أصلية من الفيرموير وأي بيانات استرداد محلية.

## هيكل المشروع

- `tools/`: سكريبتات فحص محلية تعمل من Termux.
- `reports/`: تقارير نصية ناتجة عن الفحص (لا تحتوي على ملف الفيرموير).
- `docs/`: ملاحظات التوثيق وحالة المشروع.

## بدء العمل من Termux

بعد تثبيت Git ومنح Termux صلاحية التخزين:

```bash
pkg update
pkg install git coreutils file binutils
termux-setup-storage
git clone https://github.com/ahmedsabersaid123-byte/Receiver-Games.git
cd Receiver-Games
chmod +x tools/inspect_firmware.sh
bash tools/inspect_firmware.sh ~/storage/downloads/MST-999-H2-MINI_V3.55_03112026.bin
```

السكريبت يقرأ الملف فقط ويكتب تقريرًا نصيًا داخل `reports/`. لا يقوم بتعديل الفيرموير أو الرسيفر.

## تجهيز نظام الرسيفر\n\nأُضيف Buildroot external tree داخل `buildroot-external/` لتجهيز cross-build لتطبيق اللعبة على C-SKY CK610. إعداد smoke build الحالي يبني userspace فقط ولا ينتج صورة إقلاع Qmax. راجع `buildroot-external/README.md` و`buildroot-external/board/qmax/mst999-h2-mini/README.md`.\n\n## أول مكوّن للعبة

أُضيفت نواة لعبة Snake بلغة C واختباراتها داخل `apps/receiver-games/`. هذه نواة منطقية فقط؛ لم تكتمل بعد واجهة HDMI أو ربط الريموت أو صورة الإقلاع. راجع `apps/receiver-games/README.md` و[حالة المشروع](docs/PROJECT_STATE.md) قبل أي خطوة جديدة.
