# حالة مشروع رسيفر جيمز

آخر تحديث: 2026-12-13

## واجهة الألعاب التجريبية 0.1

- أضيفت `index.html` بواجهة عربية، قائمة ألعاب، لعبة ثعبان تعمل بالأسهم، وشاشة معايرة تحفظ أسماء المفاتيح محليًا.
- أضيف `docs/PROTOTYPE.md` بشرح التشغيل والحدود.
- هذه نسخة واجهة قابلة للاختبار في المتصفح فقط؛ ليست صورة إقلاع أو Firmware للرسيفر.
- لا يمكن للمتصفح قراءة أكواد IR الخام. يلزم لاحقًا تعريف مستقبل IR في نظام التشغيل وتمرير الأحداث للواجهة.
- لم يتم اختبارها على Qmax نفسه، ولم يتم تعديل أي Firmware أو ذاكرة رسيفر.

## الجهاز

- الموديل: Qmax MST-999 H2 Mini
- المعالج الرئيسي الظاهر في صورة المستخدم: NationalChip GX6605S-NQ
- التلفزيون: 43 بوصة، توصيل HDMI متاح
- المنافذ المعروفة: HDMI OUT، USB-A، DC 12V، LNB IN، RS232 ثلاثي الأطراف
- وحدة الواجهة الأمامية: LFN-060R3G1-MK2، موصولة بخمسة أسلاك (V/G/D/C/IR). وظيفة D وC والبروتوكول غير مؤكدين.

## الفيرموير الأصلي

- الاسم: MST-999-H2-MINI_V3.55_03112026.bin
- الحجم المذكور سابقًا: نحو 3.28 MB
- SHA-256 المسجل: 868ea9d181a129875d38cca230cce02af19272024e5c55a42019f778fc6f6579
- ظهرت في مخرجات strings نصوص مثل: `ecos.bin.gz` و`chipid=0x6605` و`U-Boot` و`Compressed ROMFS` وأوامر boot/flash.
- هذه النصوص مؤشرات أولية فقط؛ لا تثبت شكل الإقلاع الفعلي أو أن كل الأجزاء قابلة للاستخراج مباشرة.

## نتائج تدقيق XBOOT – 2026-12-13

- تم فحص المستودع المحدد https://github.com/GX-OSS/xboot-gx6605s وليس الاكتفاء باسم xboot العام.
- يحتوي على تهيئة DRAM/PHY لـDDR2، وتهيئة VPU/HDMI/OSD وFramebuffer.
- وصف المنصة داخل المصدر هو CK610m Development Platform، لذلك لا يثبت توافقها مع لوحة Qmax.
- مسار startup الافتراضي يهيئ DRAM ثم يقرأ صورة XBOOT من SPI NOR إلى DRAM؛ لم يثبت أنه يقبل صورة XBOOT من USB/RAM على Qmax.
- وصفة immortal-sword.json تعرّف قسم SPI باسم xboot بطول 8 MiB، بينما المراجع المتاحة للوحة C-SKY المرجعية وإحدى صفحات Qmax MST-999 H2 Mini تذكر 4 MiB. لا تستخدم وصفة الفلاش هذه على Qmax.
- `sys_dramc_init()` لا يفحص نتيجة `dramc_wait_ready()`؛ يلزم إصلاح ذلك في فرع التطوير قبل أي اختبار مستقبلي.
- التقرير الكامل: [reports/xboot_gx6605s_qmax_audit_20261213.md](../reports/xboot_gx6605s_qmax_audit_20261213.md)

## نتائج التحقق من الذاكرة والإقلاع – 2026-12-13

- توثيق لوحة C-SKY المرجعية المبنية على GX6605S يذكر 64MB DDR2-DRAM داخل تصميم الـSoC، وذاكرة SPI Flash بسعة 4MB. صفحة مواصفات اللوحة المرجعية ومخططها يؤكدان وجود Internal DDR2.
- هذا يجعل 64MB DDR2 تقديرًا معقولًا لمنصة GX6605S، لكنه لا يثبت وحده سعة RAM الفعلية في مراجعة Qmax بعينها؛ لم نعثر على قراءة مباشرة من جهاز المستخدم أو توثيق مصنع يربط رقم مراجعة بوردة المستخدم بسعة RAM.
- عُثر على توثيق صيانة متكرر لرسيفر QMAX MST H2 MINI ذي رقم البوردة SN0960F20200113 يذكر فلاش MICRON XM25QH32B وسعة 4MB. هذه مطابقة قوية لموديل الرسيفر ورقم البوردة المنشور، لكنها لا تثبت بعد أن رقم PCB على بوردة المستخدم هو نفسه؛ صورة البوردة السابقة لم تحسم كتابة الرقم بشكل قاطع.
- شريحة XM25QH32B هي فلاش SPI NOR خارجية بسعة 4MB وفق هذه المراجع. لكن لا نساوي بينها وبين الآيسي الذي قرأ المستخدم على بوردة جهازه على أنه 5815M DG671؛ الوسم مختلف ولم يتم تحديد وظيفة هذه القطعة.
- مخطط GX6605S المرجعي يبيّن توصيل SPI flash خارجية ذات 8 أرجل على إشارات SPISCK/SPIMOSI/SPIMISO/SPICSN، كما يبيّن إشارات HDMI وUSB في تصميم التطوير. المخطط ليس مخطط Qmax ولا يثبت تطابق توصيلات اللوحة.
- صفحة لوحة التطوير C-SKY تذكر أن SPI flash ذات 4MB تحمل bootloader ومشغل الوسائط، وأن bootloader في لوحة التطوير يفحص USB ويبدأ Linux منه. هذا إثبات لسلوك لوحة التطوير فقط؛ لا يثبت أن Bootloader رسيفر Qmax يدعم USB boot أو أن صورة Linux الخاصة بلوحة التطوير متوافقة.
- مشروع gx6605s-loader يوثق بروتوكول BootROM معكوس الهندسة، ويذكر قيودًا في U-Boot ووجود إمكانية USB boot في بعض الأجهزة المدعومة. لا نعتبر ذلك طريقة تحميل مؤكدة على Qmax.
- المصادر:
  - https://github.com/c-sky/c-sky.github.io/blob/master/docs/gx6605s.md
  - https://dvbpro.ru/wp-content/uploads/2017/10/NOT_RECEIVER_Board_NationalChip_GX6605S_diagram_scheme_pcbv1.1.pdf
  - https://masrysat.com/threads/8703/
  - https://masrawysat.com/vb/showthread.php?t=3188341
  - https://github.com/rva3/gx6605s-loader

## ما نعرفه وما لم يثبت

- توجد أمثلة تطوير وتشغيل Linux وألعاب على لوحات تطوير GX6605S، لكنها لا تثبت التوافق مع لوحة هذا الرسيفر.
- لم يتم إثبات دعم الإقلاع من USB على هذا الجهاز تحديدًا.
- لم يتم تحديد بروتوكول مستقبل الأشعة أو وحدة الشاشة الأمامية بعد.
- قطعة USB Bluetooth التي جُرّبت لم تثبت أنها تدعم وحدات تحكم الألعاب.
- لا يوجد حتى الآن إثبات لتطابق إعدادات DDR أو خريطة MMIO أو تهيئة HDMI في XBOOT مع مراجعة لوحة Qmax.
- لم يتم تأكيد رقم مراجعة PCB على بوردة المستخدم، ولا تم التحقق بصريًا من وجود XM25QH32B عليها.

## الخطوة الحالية

تم تجهيز مسار CI موحد لبناء أداة C-SKY من إعداد Buildroot المرجعي ثم بناء لعبة Snake كملف ELF لمعمارية C-SKY. بعد نجاح هذا الاختبار، تكون المرحلة التالية دراسة تعريفات HDMI/framebuffer وUSB/evdev وIR على لوحة Qmax نفسها، وتحديد طريقة اختبار مؤقتة غير مدمرة. لا تُبنى صورة Qmax قابلة للإقلاع قبل توثيق تهيئة الذاكرة وواجهات اللوحة ومسار الإقلاع.

## ممنوع في المرحلة الحالية

- تفليش أو مسح SPI/NAND.
- تنفيذ أوامر bootloader مجهولة.
- توصيل RS232 قبل التحقق من ترتيب TX/RX/GND ومستويات الجهد.
- التعامل مع أطراف اللوحة وهي موصلة بالطاقة.
- استخدام إعدادات immortal-sword أو صورة XBOOT الحالية على Qmax كما هي.


## Linux build baseline and native game payload – 2026-12-13

- Inspected the full Buildroot source in https://github.com/Vincenzo-Petrolo/gx6605s_revival.
- Located `configs/csky_gx6605s_fbcon_br_defconfig`: C-SKY target, Linux 4.9.56, GX6605S DTS, framebuffer console, evtest, and Chocolate Doom + shareware WAD packages.
- Located `board/nationalchip/gx66xx/gx6605s.dts`: development-board memory map, 64MiB RAM at 0x10000000, USB/UART register addresses, and five GPIO buttons mapped to arrow/enter keys. These are not confirmed Qmax wiring or addresses.
- Located `board/nationalchip/gx66xx/gx66xx.config`: enables `CONFIG_FB_NATIONALCHIP` and framebuffer console.
- Located `genimage.cfg`: reference USB image has an 8MiB FAT boot partition and a 512MiB ext4 rootfs. It is a development-board USB image, not Qmax firmware.
- Added native game source `games/fb-snake.c`, Makefile, and README on branch `dev/fb-snake-native`. The game uses Linux fbdev and evdev only; IR works only if a compatible kernel driver exposes remote buttons as input events.
- Added `.github/workflows/native-game-check.yml` for host compiler smoke checks. Host compilation does not establish C-SKY target compatibility.
- Added `docs/GX6605S_BUILD_BASELINE.md` with source references, board differences, and the implementation order.
- Not yet built with a C-SKY cross-compiler, not run on Qmax, and no receiver boot image has been produced. Qmax DTS and USB boot support remain unverified.


## C-SKY cross-build pipeline – 2026-12-13

- Added `.github/workflows/csky-cross-build.yml` on branch `ci/csky-cross-build`.
- Workflow clones `Vincenzo-Petrolo/gx6605s_revival`, selects `csky_gx6605s_fbcon_br_defconfig`, and asks Buildroot to generate its internal C-SKY/uClibc toolchain.
- The workflow locates the generated C-SKY compiler, checks its target triple, cross-compiles `games/fb-snake.c`, and verifies the ELF header identifies C-SKY.
- The artifact is limited to the Snake executable and build metadata. The workflow does not upload the development-board `usb.img`, does not create a Qmax firmware image, and does not write to any receiver storage.
- Added `docs/CSKY_CROSS_BUILD.md` with the run procedure and interpretation of results.
- The cross-build workflow has been added but has not yet completed; its success must be verified from the Actions run before claiming a C-SKY binary exists.
