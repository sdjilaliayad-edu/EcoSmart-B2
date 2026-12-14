# EcoSmart Building

مشروع C99 يتعلّم يتوقّع استهلاك الطاقة بالكيلوواط ساعي انطلاقًا من الحرارة الداخلية والخارجية، الرطوبة، الإضاءة، ووجود الأشخاص. بنية الشبكة `5 → 8 → 4 → 1`.

هذه قاعدة الدمج للفريق. وحدة Seyf والواجهات الثلاثة من بلان الفريق جاهزين، ومعاهم نسخة من الـCSV الأصلي. Roberto يضيف `src/csv.c` و`src/main.c`، وEnzo يضيف `src/apprentissage.c`. برنامج التدريب الكامل يتجمّع من بعد إدماج هاذ الملفات.

## تجربة وحدة الشبكة

من داخل مجلد المشروع على Windows مع GCC وMinGW Make:

```powershell
mingw32-make test-reseau
```

على Linux أو WSL:

```bash
make test-reseau
```

إذا متوفر عندك GCC وحدو، نفس التجربة من PowerShell:

```powershell
gcc -Iinclude -Wall -Wextra -Wpedantic -Werror -std=c99 tests/test_reseau.c src/reseau.c -o test_reseau.exe -lm
.\test_reseau.exe
```

الاختبار يتحقق من تهيئة 89 بارامتر ومن مصفوفة الغراف، يعرض BFS وDFS، ويحفظ ويعاود يقرا `poids_demo.txt`. سطر `Parametres ou bornes invalides` متوقّع عند تجربة حفظ وزن غير صالح. سطر `Modele incompatible ou incomplet` متوقّع عند تجربة تحميل ملف ناقص. في الأخير يطبع `OK`. أوزان هذا الملف تجريبية قبل التعلّم.

## تشغيل المشروع بعد الدمج

على Linux أو WSL، من داخل المجلد:

```bash
make
./energie --auto
./energie
valgrind --leak-check=full --error-exitcode=1 ./energie --auto
```

على Windows، استعمل `mingw32-make` وبعدها `.\energie.exe --auto` أو `.\energie.exe` للقائمة. هاذ الأوامر تعتمد على تنفيذ Roberto لخيار `--auto` حسب بلان الفريق.

## الشرح والتنسيق

- [الشرح بالعربية، خطوات GitHub ورسالة الفريق](docs/GUIDE_SEYF_AR.md)
- [مسودّة الأقسام 4 و5 و6 والشفوي](docs/RAPPORT_SEYF_AR.md)
- [رسم البنية 5–8–4–1](docs/figures/architecture.png)
- [رسم الغراف مع 18 رقم و76 وصلة](docs/figures/graphe_indexe.png)
- [ملف الغراف القابل للتعديل في diagrams.net](docs/figures/graphe_indexe.drawio)
- [بلان الفريق](docs/organisation/00_PLAN_EQUIPE_ET_GITHUB.md)
- [جدول مساهمات الفريق](CONTRIBUTIONS.md)
