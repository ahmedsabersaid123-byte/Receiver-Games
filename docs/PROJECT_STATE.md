# حالة مشروع رسيفر جيمز

آخر تحديث: 2026-12-13

## الجهاز

- الموديل: Qmax MST-999 H2 Mini
- المعالج الرئيسي: NationalChip GX6605S-NQ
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

## ما نعرفه وما لم يثبت

- توجد أمثلة تطوير وتشغيل Linux وألعاب على لوحات تطوير GX6605S، لكنها لا تثبت التوافق مع لوحة هذا الرسيفر.
- لم يتم إثبات دعم الإقلاع من USB على هذا الجهاز تحديدًا.
- لم يتم تحديد بروتوكول مستقبل الأشعة أو وحدة الشاشة الأمامية بعد.
- قطعة USB Bluetooth التي جُرّبت لم تثبت أنها تدعم وحدات تحكم الألعاب.
- لا يوجد حتى الآن إثبات لتطابق إعدادات DDR أو خريطة MMIO أو تهيئة HDMI في XBOOT مع مراجعة لوحة Qmax.

## بحث منفذ RS232 / GX Loader – 2026-12-13

- ظهر مصدر مجتمعي يذكر QMAX 999 H2 MINI بالاسم ضمن قائمة أجهزة GXDownloader_boot V1.0.3.2 لمعالجات GX6605S/GX6605. هذا دليل قوي على وجود مسار خدمة تسلسلي محتمل لعائلة الجهاز، لكنه ليس توثيقًا من الشركة ولا اختبارًا على نفس مراجعة البوردة.
- مستودع `rva3/gx6605s-loader` يوثق بروتوكول BootROM الخاص بـGX6605S لتحميل مرحلة مساعدة إلى RAM؛ هذا لا يعني أن ملف XBOOT العادي يمكن إرساله مباشرة عبر المنفذ.
- مستودع `matu6968/libre-gxdl` مفيد لفهم GxLoader، لكن الاختبارات المذكورة فيه على GX6702/GX6706، فلا نعتبره أداة مؤكدة لجهازنا.
- مستودع `c-sky/tools` يحتوي ملف المساعدة `gx6605s-generic-sflash.boot` ومواد تنزيل تسلسلي خاصة بـGX6605S، لكنها أمثلة لوحة تطوير وليست إثباتًا لتوصيلات أو خريطة Qmax.
- مصدر مجتمعي ثانٍ يسرد Qmax H2 Mini ضمن توافق GXDownloader_boot V1.0.3.2، ما يعزز احتمال وجود مسار خدمة تسلسلي لعائلة H2 Mini، دون حسم اختلاف مراجعات البوردة.
- التقرير: [reports/qmax_serial_loader_research_20261213.md](../reports/qmax_serial_loader_research_20261213.md)

## الخطوة الحالية

التحقق من نوع الإشارة وترتيب أطراف المنفذ ومراجعة البوردة نفسها، ثم تحديد ملف المساعدة/اللودر المطابق. لا نرسل أي بيانات إلى الجهاز قبل إثبات التوصيل والمستويات الكهربائية. بعد التعرف على اللوحة، نخطط لاختبار قراءة/تعريف غير مدمّر فقط.

## ممنوع في المرحلة الحالية

- تفليش أو مسح SPI/NAND.
- تنفيذ أوامر bootloader مجهولة.
- توصيل RS232 قبل التحقق من ترتيب TX/RX/GND ومستويات الجهد.
- التعامل مع أطراف اللوحة وهي موصلة بالطاقة.
- استخدام إعدادات `immortal-sword` أو صورة XBOOT الحالية على Qmax كما هي.


## بحث مسارات الإقلاع GX6605S – 2026-12-13

- تقرير جديد: [reports/gx6605s_usb_boot_path_research_20261213.md](../reports/gx6605s_usb_boot_path_research_20261213.md).
- مستودع rva3/gx6605s-loader يميز بين تحميل BootROM التسلسلي لصورة GxLoader مؤقتة وبين الإقلاع من USB بواسطة Bootloader الموجود في SPI. هذان مساران مختلفان؛ لا يعني الأول أن XBOOT العادي يُرسل مباشرة عبر RS232.
- توثيق لوحة C-SKY GX6605S يذكر أن Bootloader اللوحة المرجعية يكتشف Linux على USB تلقائيًا، مع HDMI framebuffer بدقة 1280x720 وذاكرة DDR2 بسعة 64MB. هذه مواصفات لوحة تطوير، وليست إثباتًا لتوافق Qmax.
- مصدر مجتمعي يسرد QMAX 999 H2 MINI ضمن أجهزة GXDownloader، ما يدعم وجود مسار خدمة تسلسلي لعائلة الجهاز، دون أن يثبت إمكانية تشغيل نظام ألعاب مخصص.
- **تغيير الأولوية:** نبحث أولًا إمكانية USB boot غير المدمّر على Qmax، ونفحص متطلبات صورة Buildroot المرجعية. لا نستخدم صورة اللوحة المرجعية كما هي ولا نغيّر SPI.
- أول إنجاز مستهدف: نمط اختبار HDMI من إقلاع مؤقت/USB دون تعديل ذاكرة SPI؛ ثم اختبار إدخال USB؛ وبعدهما Snake.
- لا تزال مراجعة البوردة، RAM، إعدادات HDMI/USB، وسياسة الإقلاع الخاصة بـQmax غير مثبتة. لا يوجد ملف قابل للإقلاع لهذا الجهاز حتى الآن.


## شرط التحكم بالريموت الأصلي – 2026-12-13

- أولوية المستخدم: ريموت الرسيفر الأصلي هو وسيلة التحكم الأساسية والضرورية؛ USB للكيبورد/يد التحكم إضافة اختيارية فقط.
- عُثر على سجل إقلاع حقيقي لنظام Linux على جهاز GX6605S يعرض: `Nationalchip IRR Driver` ثم `input: goxceed remote control as /class/input/input0`. هذا دليل مباشر أن تعريف مستقبل الأشعة NationalChip IRR يعمل كجهاز إدخال في إعداد Kernel واحد على الأقل لعائلة GX6605S، وليس إثباتًا أنه متوافق تلقائيًا مع مراجعة Qmax الحالية أو أن خريطة أزرار الريموت معروفة.
- نستخدم Linux input/evdev كطبقة موحدة: ريموت IR أساسي، وUSB HID اختياري. لا نفترض بروتوكول NEC أو أكواد الأزرار قبل اكتشافها.
- واجهة الاختبار ستعرض اسم الزر/scancode المستلم؛ ثم نربط الأسهم وOK وBack/Exit وMenu وأزرار اللعب. يجب التعامل مع IR repeat codes، إذ لا تتصرف كل أجهزة IR مثل لوحة المفاتيح من ناحية key-up.
- USB keyboard/gamepad دعم إضافي لا يمنع الإقلاع عند عدم توصيله.
- التقرير: [reports/qmax_remote_first_input_research_20261213.md](../reports/qmax_remote_first_input_research_20261213.md)


## مصدر تعريف الريموت NationalChip IRR – 2026-12-13

- عثرنا على كود مصدر فعلي لتعريف NationalChip IRR في مستودع Kernel عام: `jason-go/RDK-V-linux-4.9.y` داخل `drivers/misc/nationalchip/gx_irr`.
- اسم خيار البناء هو `CONFIG_GX_IRR`، واسم توافق Device Tree هو `nationalchip,gx-irr`.
- التعريف يسجل جهاز إدخال باسم `goxceed remote control` ويرسل أحداث أزرار Linux عبر input subsystem.
- الكود يحتوي محللات لأكثر من تنسيق، منها NEC، لكن ده لا يثبت بروتوكول ريموت Qmax.
- **نقطة مهمة:** الكود يعتمد على معامل `keymap`؛ لو خريطة الأزرار غير موجودة، تفعيل التعريف وحده لا يضمن أن الأزرار هتطلع كأحداث صالحة. لازم نجهز خريطة ونختبرها على الريموت الأصلي.
- ملف Device Tree مرجعي `gemini_generic.dts` يحدد منطقة سجلات ومقاطعة وترددات لمستقبل IR. القيم دي خاصة باللوحة المرجعية وممنوع نسخها إلى Qmax قبل إثبات مطابقتها.
- إعداد C-SKY `gx66xx_defconfig` يفعّل `CONFIG_INPUT_EVDEV=y`، وده مناسب لقراءة الأحداث من `/dev/input/event*`. إعداد USB HID لازم نفعّله صراحةً كميزة اختيارية؛ وجود EHCI/OHCI وحده لا يثبت دعم كيبورد أو يد USB.
- قرارنا: ندرس نقل تعريف GX_IRR إلى فرع C-SKY المستخدم للمشروع، لكن لا نعتبره جاهزًا لـQmax. الريموت الأصلي يظل شرط قبول أساسي، مع شاشة اختبار للأزرار.
- التقرير المحدث: [reports/qmax_remote_first_input_research_20261213.md](../reports/qmax_remote_first_input_research_20261213.md)
- المصادر:
  - https://github.com/jason-go/RDK-V-linux-4.9.y/tree/master/drivers/misc/nationalchip/gx_irr
  - https://github.com/jason-go/RDK-V-linux-4.9.y/blob/master/arch/csky/boot/dts/gemini_generic.dts
  - https://github.com/c-sky/linux-4.9.y/blob/master/arch/csky/configs/gx66xx_defconfig


### تدقيق قابلية نقل تعريف IR – نتيجة إضافية

- تم فحص ملف C-SKY الأصلي `arch/csky/boot/dts/gx6605s.dts`: يحتوي على EHCI/OHCI وأزرار GPIO للوحة التطوير، لكنه لا يحتوي على عقدة `gx_irr`.
- عقدة IR التي وجدناها في `gemini_generic.dts` تابعة لمنصة باسم Gemini في مستودع NationalChip آخر؛ لا يجوز اعتبار عنوان السجلات أو IRQ أو الترددات فيها إعدادات GX6605S، فضلًا عن Qmax.
- تعريف GX_IRR يستدعي `gx_chip_id_probe()`، والدالة موجودة في `gx_chip_id.c` في المستودع الآخر، لكن لم نجدها في فرع C-SKY upstream الذي نخطط للبناء عليه. مسار تعريف GX6605S في هذا المساعد يعتمد أيضًا على قيمة `chipid=0x6605` في bootargs.
- النتيجة: وجدنا عائلة التعريف وسلوكه، لكن لا نملك حتى الآن Device Tree موثقًا لمستقبل IR على GX6605S/Qmax. لا نضيف عنوانًا أو مقاطعة أو ترددًا أو pin mux بالتخمين.
- التقرير المحدث: [reports/qmax_remote_first_input_research_20261213.md](../reports/qmax_remote_first_input_research_20261213.md)


### مسار اكتشاف أكواد الريموت قبل إنشاء Keymap – 2026-12-13

- في مصدر GX_IRR، معالج المقاطعة يفك كود زر IR ويضع قيمة 32-bit في FIFO قبل محاولة مطابقة الكود مع Keymap.
- الدرايفر يسجل أيضًا Misc Device باسم `gxirr0`، وواجهة القراءة تسحب الكود المفكوك من FIFO. عند تشغيل الدرايفر بإعداد صحيح، يمكن لبرنامج تشخيصي قراءة الأكواد (المسار المعتاد للجهاز هو `/dev/gxirr0`) حتى قبل تجهيز Keymap.
- بدون Keymap، لا يجد الدرايفر زرًا مطابقًا ولا يرسل حدث EV_KEY mapped؛ لكن مسار FIFO التشخيصي يستقبل الكود المفكوك وفق المصدر. هذا يتيح لنا جمع أكواد الريموت الأصلي ثم إنشاء Keymap بدل التخمين.
- هذا استنتاج من كود المصدر، وليس إثباتًا أن الجهاز الحالي ينشئ `/dev/gxirr0` أو أن الدرايفر يعمل على Qmax.
- تهيئة الدرايفر تعتمد فعليًا على Device Tree: منطقة سجلات MMIO، IRQ، وخصائص `clock-frequency` و`system-clock-frequency`، إضافة إلى مسار تعريف الشريحة. لا نكتب عقدة DT بقيم تخمينية.
- مخطط لوحة تطوير GX6605S المنشور يبيّن إشارة IR على الشريحة منفصلة عن أزرار GPIO. لكنه ليس مخطط Qmax ولا يُستخدم لتحديد أطراف فعلية على بوردة الرسيفر.
- التقرير: [reports/qmax_remote_first_input_research_20261213.md](../reports/qmax_remote_first_input_research_20261213.md)
- مخطط المرجع: https://dvbpro.ru/wp-content/uploads/2017/10/NOT_RECEIVER_Board_NationalChip_GX6605S_diagram_scheme_pcbv1.1.pdf


### توضيح سجل الإقلاع المرجعي للريموت

- عند فتح Issue الخاص بسجل GX6605S كاملًا، ظهر أن الجهاز المذكور كان Generic board بمعالج GX6605S ويعمل بنواة Linux 2.6.27.55.
- سطر Kernel command line يتضمن `chipid=0x6605`، وبعده يظهر `gx_chip_id: 0x6605` ثم يسجل Nationalchip IRR جهاز الإدخال. ده يفسر آلية تعريف الشريحة التي يعتمد عليها كود GX_IRR المرشح.
- صاحب السجل ذكر أيضًا اختلاف نوع الـ tuner عن جهازه، لذلك نستخدم السجل كدليل على وجود IRR driver في جهاز من عائلة GX6605S فقط، وليس كإثبات تطابق كامل مع Qmax.
- المصدر: https://github.com/McMCCRU/gx6605s_linux_fw_build/issues/3
- التقرير: [reports/qmax_remote_first_input_research_20261213.md](../reports/qmax_remote_first_input_research_20261213.md)


## فحص فيرموير Qmax V3.55 – 2026-12-13

- استلمنا الملف `MST-999-H2-MINI_V3.55_03112026.bin` وفُحص قراءة فقط.
- الحجم الفعلي: 3,277,056 بايت (`0x320100`، نحو 3.13 MiB).
- SHA-256: `868ea9d181a129875d38cca230cce02af19272024e5c55a42019f778fc6f6579`.
- ظهرت نصوص Bootloader مثل `chipid=0x6605` و`GX6605S` و`U-Boot` و`usbdown` و`serialdown` و`ecos.bin.gz`.
- عند الإزاحة `0x17F00` يوجد جدول داخلي يبدأ بـ`AA BC DE FA` وعدد الأقسام 5، وتظهر أسماء `BOOT` و`TABLE` و`KERNEL` و`ROOT` و`DATA`.
- لم نجد أسماء IR أو keymap واضحة في النصوص القابلة للبحث، لكن الحمولة لم تُفك بعد؛ لذلك لا نستنتج أن إعداد الريموت غير موجود.
- لم يتم تشغيل الملف أو تعديله أو تفليشه، ولم نستخدم أداة فك مجهولة.
- التقرير التفصيلي: [reports/qmax_firmware_v355_static_analysis_20261213.md](../reports/qmax_firmware_v355_static_analysis_20261213.md)
- الخطوة التالية: تحليل جدول الأقسام واستخراج نسخ مؤقتة للقراءة فقط، ثم فحص ROOT/KERNEL بحثًا عن إعدادات IR. لا تفليش ولا إعادة تغليف.


## استخراج ROOT من فيرموير V3.55 – 2026-12-13

- تم العثور على CramFS little-endian v2 عند الإزاحة المطلقة `0x2A3100`، بحجم `0x5C000` (376,832 بايت)، ويعلن عن 97 كتلة و25 ملفًا.
- تم تحليل شجرة الملفات وفك الملفات المقروءة من نسخة مؤقتة للقراءة فقط.
- `/etc/gx.cfg` يحدد `MODEID=Qmax MINI FTA` و`CUSTOMERID=65` و`HARDWAREID=5` و`RCUTYPE=53` و`FRANTPANNELTYPE=0` و`SWVERSION=100`.
- `/etc/gui.cfg` فارغ؛ لا نخلط بينه وبين `/etc/gx.cfg`.
- `/etc/fstab` يذكر تركيب `/dev/flash/0/4` على `/home/gx` بنظام `minifs`. مجلد `/home/gx` داخل CramFS هو نقطة تركيب فارغة؛ قد تكون ملفات التطبيق في ذلك القسم المنفصل، لكن لم نثبت بعد هل بياناته موجودة في حزمة التحديث.
- لم نعثر في ملفات ROOT النصية على تعريف أو keymap واضح للريموت. قيمة `RCUTYPE=53` مؤكدة كإعداد فقط، ولا نعرف حتى الآن مدلولها أو أكواد الأزرار التي تقابلها.
- تصحيح مهم: ROOT هو CramFS؛ MinIFS هو النظام المشار إليه في fstab للقسم `/dev/flash/0/4`.
- التقرير: [reports/qmax_firmware_v355_static_analysis_20261213.md](../reports/qmax_firmware_v355_static_analysis_20261213.md)
- التالي: تحديد حدود KERNEL وDATA وفحصهما قراءة فقط بحثًا عن ملفات النظام وتعريف IR. لا تفليش أو إعادة تغليف.


## تحليل حدود أقسام V3.55 – 2026-12-13

- فُك تنسيق جدول الأقسام عند `0x17F00`: توقيع `AA BC DE FA`، خمسة سجلات، كل سجل 24 بايت. الحقول بعد الاسم تتوافق مع الحجم الكلي والحجم المستخدم وعنوان البداية، ثم حقل خصائص لم يُفسّر بعد.
- الحدود: BOOT `0x000000/0x017E00`، TABLE `0x017E00/0x200`، KERNEL `0x018000/0x28B000`، ROOT `0x2A3000/0x73000`، DATA `0x316000/0xEA000`.
- حجم KERNEL المستخدم في الجدول `0x27D81E`. لم يُتعرف عليه بعد كملف أو نظام ملفات قياسي؛ entropy مرتفع جدًا ولا توجد ترويسة ROMFS واضحة أو أعضاء gzip صالحة مؤكدة. لا نستنتج التشفير من ذلك.
- ROOT يبدأ عند `0x2A3000`، وترويسة CramFS مؤكدة عند `0x2A3100`.
- حقل DATA المستخدم يساوي صفرًا، لكن ملف التحديث يمتد إلى `0x320100` ويتضمن `0xA100` بايت من نطاق DATA، وبعضها غير `0xFF`. هذا التعارض غير مفسر؛ لا نصنف البايتات كملفات أو keymap.
- التقرير: [reports/qmax_firmware_v355_static_analysis_20261213.md](../reports/qmax_firmware_v355_static_analysis_20261213.md)
- التالي: تحليل الترويسات حول KERNEL وبنية BOOT/TABLE للعثور على تنسيق الحمولة. قراءة فقط؛ لا تعديل أو تفليش.


## قرار تصميم التحكم وخطة إدخال النظام – 2026-12-13

### معايرة ريموت المستخدم

- تم اعتماد شاشة إعداد أولية قبل اللعب (Controller Setup / Calibration).
- يطلب النظام وظيفة محددة مثل «رفع الصوت»، ثم ينتظر ضغطة من الريموت، يعرض الكود/الإشارة المستقبلة، ويطلب ضغطة ثانية للتأكيد قبل الحفظ.
- تُحفظ خريطة الأزرار كإعداد عام، مع إمكانية إعادة المعايرة وتعديل الربط لاحقًا.
- كل لعبة تقرأ طبقة أوامر موحدة وتستطيع تعريف توزيع أزرار خاص بها؛ مثال: VOL+ للاتجاه لأعلى في Snake، أو وظيفة مختلفة في لعبة سباق.
- يجب كشف تعارض تعيين نفس الزر لوظيفتين، والسماح به فقط إذا كان مقصودًا في سياق اللعبة.
- لا نعرض أكوادًا متوقعة على أنها حقيقية: الأكواد لا تُعرف إلا من مستقبل IR الفعلي على Qmax والريموت المستخدم.
- الريموت الأصلي هو وحدة التحكم الأساسية المطلوبة. USB keyboard/gamepad دعم إضافي اختياري.
- تظل صفحة اختبار IR الخام خطوة تشخيصية قبل المعايرة الرسومية، وتعتمد على نجاح تعريف GX_IRR وتهيئة Qmax الصحيحة.

### استراتيجية التثبيت الآمنة

- **لا نفرمت ولا نمسح ولا نعيد تفليش النظام الأصلي في المرحلة الحالية.** ملف V3.55 محفوظ للتحليل فقط ولا يُستخدم كإذن للكتابة على الجهاز.
- الأولوية هي بناء صورة Linux/Buildroot اختبارية على USB إن ثبت أن Bootloader الموجود على Qmax يدعم USB boot، مع الحفاظ على SPI/الفيرموير الأصلي دون تغيير.
- أول اختبار مستهدف: إقلاع مؤقت/USB يعرض نمط HDMI بسيطًا؛ ثم اختبار IR والريموت؛ ثم إدخال USB اختياري؛ ثم أول لعبة بسيطة.
- وجود USB boot على لوحة C-SKY المرجعية لا يثبت وجوده على Qmax. يجب إثبات سياسة الإقلاع على مراجعة الجهاز نفسها قبل الاعتماد عليها.
- إذا لم يتوفر USB boot، نبحث عن مسار تحميل مؤقت غير دائم ومثبت التوافق، ونوثق الاسترداد/الرجوع قبل أي كتابة دائمة.
- لا تفليش SPI/NAND، ولا مسح أقسام، ولا أوامر Bootloader مجهولة، ولا استخدام صورة لوحة تطوير كما هي. أي تثبيت دائم يحتاج نسخة احتياطية موثوقة كاملة وخطة استرداد مجرّبة وموافقة صريحة منفصلة.

### ترتيب مراحل التنفيذ

1. إكمال تحليل حاوية فيرموير V3.55 وتحديد ما يمكن استخراجه قراءة فقط.
2. تحديد مراجعة البوردة وذاكرة RAM وتهيئة HDMI/USB ومصدر معلومات Device Tree/IR دون تخمين.
3. تجهيز Kernel/Buildroot مع framebuffer وevdev وUSB HID اختياري وتعريف IR بعد استكمال متطلباته.
4. إثبات طريقة تشغيل غير مدمّرة على الجهاز.
5. اختبار HDMI، ثم استقبال أكواد الريموت، ثم معايرة الأزرار وحفظ keymap.
6. بناء القائمة الرئيسية ثم أول لعبة واختبارها بالريموت وحده.

هذه قرارات تصميم وخطة عمل، وليست ادعاءً أن صورة النظام جاهزة أو أن USB boot قد ثبت على Qmax.


## تفضيل المستخدم لمسار التحميل – 2026-12-13

- المستخدم لا يشترط الاحتفاظ بالسوفت الأصلي ويرغب في استبداله بنظام رسيفر جيمز عند الجاهزية؛ هذا لا يُعد موافقة على تنفيذ كتابة غير مفهومة أو استخدام صورة غير مطابقة.
- لا توجد فلاشة USB متاحة حاليًا. التفضيل الحالي هو دراسة التحميل من هاتف Android عبر OTG وواجهة USB-to-Serial إلى منفذ الخدمة ذي الثلاثة أطراف.
- مصادر مجتمعية تذكر Qmax 999 H2 Mini ضمن قائمة توافق GXDownloader_boot لمعالجات GX6605S/GX6605؛ هذا دليل أولي على مسار خدمة محتمل وليس تأكيدًا كهربائيًا أو ضمانًا لمراجعة البوردة الحالية.
- بروتوكول BootROM في مستودع rva3/gx6605s-loader يحمّل GxLoader بصيغة خاصة؛ لا يعني أن ملف Linux/Buildroot عادي يمكن إرساله مباشرة عبر UART. يجب التمييز بين تحميل مؤقت إلى RAM وبين أوامر الكتابة إلى SPI.
- قبل توصيل الهاتف: تحديد ما إذا كانت واجهة 3-pin TTL UART أم RS232 voltage-level، والتحقق من ترتيب الإشارات ومحول USB-Serial المناسب. لا توصيل مباشر ولا تجريب أطراف.
- لا يوجد حتى الآن نظام Qmax قابل للإقلاع أو صورة نهائية مطابقة للوحة. لا تبدأ أي عملية مسح/كتابة حتى اكتمال البناء والتحقق من خريطة الذاكرة وخطة الاسترداد.


## إعادة فحص V3.55 بعد إعادة رفع الملف – 2026-12-13

- أُعيد رفع الملف الأصلي وفُحص مباشرة؛ الحجم 3,277,056 بايت، وSHA-256 مطابق تمامًا للبصمة السابقة: `868ea9d181a129875d38cca230cce02af19272024e5c55a42019f778fc6f6579`.
- قسم BOOT يحتوي نصوصًا مثل `romfs` و`ecos.bin.gz` و`zlibmode` و`U-Boot` وأوامر `serialdown` و`usbdown` و`flash`. لم تظهر سلسلة `ecos.bin.lzma` في BOOT.
- أُعيد فحص قسم KERNEL عند `0x18000` بطول مستخدم `0x27D81E`. لم تظهر ترويسة ROMFS قياسية أو gzip/XZ/ELF/uImage أو LZMA-Alone header صالح.
- محاولات فك قياسية عند بداية KERNEL وبعد حذف 8 بايت وعند موضع `+0x100` لم تنتج ملفًا مفكوكًا صالحًا. Entropy المقاس `7.99993`؛ قد يكون ضغطًا كثيفًا أو تشفيرًا أو تنسيقًا خاصًا، ولا يثبت التشفير.
- توجد عينات GX6605S من لوحات أخرى تحتوي ROMFS و`ecos.bin.lzma`، لكن لا يجوز إسقاط ذلك على Qmax دون دليل. لا يوجد حتى الآن استخراج مؤكد لـeCos/ROMFS من ملف Qmax.
- التقرير التفصيلي المحدّث: [reports/qmax_firmware_v355_static_analysis_20261213.md](../reports/qmax_firmware_v355_static_analysis_20261213.md).
- القرار: لا تجربة لإزالة بايتات عشوائية ولا تشغيل أدوات فك مجهولة ولا إرسال/تفليش. نحتاج عينة كاملة من نفس مراجعة Qmax أو مواصفة موثوقة لتنسيق KERNEL.



## أول مكوّن برمجي للعبة Snake – 2026-12-13

- أُضيف مجلد `apps/receiver-games/core/` وفيه نواة لعبة Snake بلغة C مستقلة عن مكتبات الرسوميات.
- حجم اللوحة المنطقي 24×16، مع حركة واتجاهات، منع الانعكاس الفوري، توليد طعام لا يتداخل مع الثعبان، نقاط، تصادم الجدار، وحالة الفوز عند امتلاء اللوحة.
- أُضيفت اختبارات C وحزمة Makefile لتشغيلها بالأمر `make -C apps/receiver-games/core test`.
- أُضيف GitHub Actions workflow لتشغيل الاختبارات عند تغييرات مجلد اللعبة.
- ملفات التنفيذ:
  - `apps/receiver-games/core/game.h`
  - `apps/receiver-games/core/snake.c`
  - `apps/receiver-games/core/test_snake.c`
  - `apps/receiver-games/core/Makefile`
  - `apps/receiver-games/README.md`
- **حدود الإنجاز الحالي:** هذه نواة قواعد اللعبة فقط، وليست شاشة لعبة مكتملة أو قائمة رئيسية أو صورة نظام قابلة للإقلاع. لم تُنفّذ بعد طبقة الرسم على HDMI ولا ربط الريموت الفعلي ولا معايرة IR. لم يظهر تشغيل CI بعد لحظة إضافة الـworkflow؛ لذلك لا نسجل الاختبارات على أنها نجحت حتى يظهر سجل تشغيل ناجح.
- الخطوة البرمجية التالية: واجهة framebuffer بسيطة للقائمة واللعبة، مع فصل مصدر الإدخال عن منطق اللعبة. ربط الريموت لن يُعتمد قبل إثبات تعريف IR وقراءة الأكواد الفعلية على Qmax.


## Integrated framebuffer application milestone — 2026-12-13

Added a first generic Linux framebuffer application under `apps/receiver-games/platform/`:
- Main menu with Snake, remote calibration, input test, and exit.
- Snake board and score rendered directly through Linux fbdev (`/dev/fb0`).
- Input discovery through Linux evdev (`/dev/input/event*`).
- On-screen five-action calibration (UP/DOWN/LEFT/RIGHT/OK), requiring two distinct key-down events per action and saving Linux key codes to `RG_CONFIG` or `/home/gx/receiver-games-controls.cfg`.
- Build command: `make -C apps/receiver-games/platform`.
- Existing core tests: `make -C apps/receiver-games/core test`.
- GitHub Actions workflow now tests the game core and compiles the framebuffer application.

Important limits:
- This is a generic Linux fbdev/evdev prototype, not an XBOOT/eCos app and not a Qmax boot image.
- Calibration can only capture buttons if the running kernel already exposes the IR remote through evdev. It does not read raw NationalChip IR FIFO data and does not replace the still-unported GX_IRR driver.
- The target's framebuffer pixel format, fbdev presence, evdev device permissions, IR device tree/IRQ/clocks, and actual remote events remain unverified on Qmax.
- No actual Qmax cross compiler/toolchain or bootable kernel/rootfs image has been produced.
- Do not attempt installation or serial flashing from this prototype.
- CI run was triggered for commit 79516c3e82e2ce226894bde9c9c89d446a9baad1 and was queued at last inspection; don't report build success until the run completes successfully.


### CI verification update — 2026-12-13

- Initial framebuffer build workflow exposed two compiler warnings treated as errors (font loop indentation and evdev path truncation).
- Both were corrected.
- GitHub Actions run for commit `37a5d8de91cda09eda537059f9d3be1a418f1920` completed with **success**: Snake core tests passed and the generic Linux framebuffer application compiled successfully on Ubuntu.
- This verifies host compilation only. It is not a C-SKY cross-build and does not validate framebuffer, IR, or boot compatibility on Qmax.


## Buildroot integration and Qmax board skeleton — 2026-12-13

- Added `buildroot-external/` as a Buildroot external tree named `RECEIVER_GAMES`.
- Added package `BR2_PACKAGE_RECEIVER_GAMES`; its local-source recipe cross-compiles the existing framebuffer app with Buildroot's `TARGET_CC` and installs `/usr/bin/receiver-games`.
- Added MIT license file for the app and connected the Buildroot package's license metadata to it.
- Added `buildroot-external/board/qmax/mst999-h2-mini/` bring-up notes and a generic Linux feature fragment for framebuffer, evdev, and optional HID.
- The package recipe is independent of Qmax board support: a matching C-SKY toolchain and working fbdev/evdev kernel are still required.
- Improved framebuffer pixel output to use the active framebuffer's reported RGB/transparency bitfields and x/y offsets instead of assuming RGB565/888 layout.
- No Qmax-specific DTS, DRAM initialization, HDMI registers, IR IRQ/MMIO/clocks, bootloader config, or flash-write recipe has been added. This is intentional.
- No Qmax defconfig or bootable image exists yet. The reference GX6605S dev-board defconfig/DTS is not used as a substitute.
- Next technical gate: select/pin a reproducible Buildroot+C-SKY toolchain source, then obtain Qmax-specific memory/display/IR data from the exact board or matching firmware/source. Only then can a Qmax kernel and temporary-boot test image be produced.


### C-SKY userspace cross-build preparation — 2026-12-13

- Reviewed C-SKY Buildroot `master_backup` at pinned commit `a6436748da8ece8865971fd303aa43c41d436294` (2019-08-22).
- Its reference GX6605S DTS declares 64 MiB RAM at `0x10000000`, EHCI/OHCI, UART and GPIO buttons. These are development-board values only and were not copied into Qmax files.
- Added `buildroot-external/configs/qmax_userspace_smoke_defconfig`: C-SKY CK610 + uClibc + Linux 4.9 headers + Receiver Games package + rootfs tar. It deliberately does not enable the kernel.
- Added `buildroot-external/scripts/build-userspace-smoke.sh`, pinned to the C-SKY Buildroot commit, to build the C-SKY userspace package on a Linux build host.
- This smoke build has not yet been executed. No C-SKY target binary has been generated or run on Qmax.
- Updated CI to syntax-check the helper script and validate required external-tree files in addition to the native host compile/tests.


### Latest CI verification

- Workflow file was corrected after a malformed path-filter edit produced a workflow run with no jobs.
- Corrected workflow run for commit `03a3aa74dc35172c807a7546093d8bc8ac6d072d` completed successfully.
- Passed: Snake core tests, native framebuffer app compilation, cleanup, and Buildroot external-tree file/shell-syntax checks.
- This still does not execute the full pinned C-SKY Buildroot smoke build or produce a Qmax boot image.
- Reference comparison report: `reports/csky_reference_buildroot_dts_review_20261213.md`.
