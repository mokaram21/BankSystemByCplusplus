## Bank System Console Application

تطبيق كونسول بسيط لإدارة عمليات بنكية أساسية (تعليمية). يحتوي المستودع على أكثر من ملف/نسخة من التطبيق.

### الملفات الموجودة

-   `BankSystem.cpp`
-   `BankExtanstion2.cpp`
-   `BankSystemV2.0.0.cpp`

قد تمثل هذه الملفات نسخًا/تحديثات مختلفة للتطبيق. اختر الملف الذي تريد بناءه وتشغيله حسب النسخة المناسبة لك.

### الميزات

#### الميزات الأساسية

-   إدارة العملاء: إضافة، تعديل، حذف، وعرض تفاصيل العميل
-   إدارة الحسابات: فتح وإغلاق الحسابات بأنواعها الأساسية (جاري/توفير)
-   العمليات المالية: إيداع، سحب، وتحويل داخلي بين الحسابات
-   الاستعلام عن الرصيد لكل حساب
-   كشف حساب/سجل الحركات مع عرض التاريخ ونوع العملية والمبلغ
-   البحث والفرز لقوائم العملاء والحسابات (حسب الاسم/الرقم)
-   التحقق من صحة المدخلات ومعالجة الأخطاء برسائل واضحة
-   حفظ البيانات محليًا في ملفات نصية/CSV (قابلة للنقل بين الأجهزة)

#### ميزات إضافية مقترحة (يمكن تنفيذها لاحقًا)

-   تقرير ملخّص: إجمالي الودائع والسحوبات وعدد الحسابات الفعّالة
-   دعم صلاحيات بسيطة (مشرف/مستخدم) عبر PIN أو كلمة مرور
-   دعم أنواع حسابات إضافية ورسوم/فوائد شهرية
-   تصدير التقارير إلى CSV/JSON
-   تسجيل السجلات (Logging) لأغراض التتبّع

### المتطلبات

-   C++17 أو أحدث
-   أحد المترجمات التالية:
    -   MinGW g++ (Windows) أو MSYS2
    -   clang++
    -   MSVC (Visual Studio)

### طريقة البناء والتشغيل (مثال باستخدام g++)

نفّذ أحد الأوامر التالية بحسب الملف الذي تريد بناءه:

```bash
g++ -std=c++17 -O2 -o BankSystemV1 BankSystem.cpp
g++ -std=c++17 -O2 -o BankSystemV2 BankExtanstion2.cpp
g++ -std=c++17 -O2 -o BankSystemV2_0_0 "BankSystemV2.0.0.cpp"
```

ثم شغّل الملف التنفيذي الناتج:

```bash
./BankSystemV1
# أو
./BankSystemV2
# أو
./BankSystemV2_0_0
```

ملاحظة: على Windows قد تحتاج إلى:

```powershell
BankSystemV1.exe
```

### الرفع إلى GitHub (خطوات سريعة)

1. تهيئة المستودع محليًا:

```bash
git init
git add .
git commit -m "Initial commit"
```

2. أنشئ مستودعًا جديدًا على GitHub ثم اربط العنوان البعيد (استبدل USERNAME و REPO):

```bash
git branch -M main
git remote add origin https://github.com/USERNAME/REPO.git
git push -u origin main
```

---

## English

Simple console C++ application for basic banking operations (for learning/demo). The repository contains multiple source files/versions.

### Files

-   `BankSystem.cpp`
-   `BankExtanstion2.cpp`
-   `BankSystemV2.0.0.cpp`

These may represent different versions. Build the one you intend to run.

### Features

#### Core Features

-   Customer management: create, update, delete, and view customer details
-   Account management: open/close accounts (Checking/Savings)
-   Transactions: deposit, withdraw, and internal transfers between accounts
-   Balance inquiry per account
-   Statement/history with date, type, and amount
-   Search and sort for customers/accounts (by name/id)
-   Input validation and clear error handling
-   Local file persistence using plain text/CSV files

#### Planned/Optional Enhancements

-   Summary reports: total deposits/withdrawals and active accounts
-   Simple roles (admin/user) via PIN or password
-   Additional account types and monthly fees/interests
-   Export reports to CSV/JSON
-   Logging for troubleshooting and audit

### Requirements

-   C++17 or newer
-   A C++ compiler: MinGW g++, clang++, or MSVC

### Build & Run (g++ examples)

```bash
g++ -std=c++17 -O2 -o BankSystemV1 BankSystem.cpp
g++ -std=c++17 -O2 -o BankSystemV2 BankExtanstion2.cpp
g++ -std=c++17 -O2 -o BankSystemV2_0_0 "BankSystemV2.0.0.cpp"
```

Run the produced executable:

```bash
./BankSystemV1
# or
./BankSystemV2
# or
./BankSystemV2_0_0
```

On Windows you may run `BankSystemV1.exe`, etc.

### Push to GitHub

```bash
git init
git add .
git commit -m "Initial commit"
git branch -M main
git remote add origin https://github.com/USERNAME/REPO.git
git push -u origin main
```

---

إذا رغبت، أضف وصفًا أدق للميزات وكيفية الاستخدام بناءً على النسخة التي ستعتمدها.
