# Lab 01: Parallel Programming & OpenMP Basics

## 📌 المفاهيم الأساسية (Key Concepts & Definitions)

* **Parallel Programming:**
  * **Definition:** A type of computing where many calculations or tasks are carried out at the same time by dividing problems into smaller parts solved simultaneously using multiple processors/cores.
  * **الشرح:** بدل ما تشغّل البرنامج خطوة ورا التانية على معالج واحد (Sequential)، بتقسم المشكلة الكبيرة لحتت صغيرة وتخلي كذا Core يحلوها في نفس اللحظة عشان توفر وقت وتتعامل مع بيانات أضخم.

* **Memory Architectures:**
  * **Shared Memory:** Multiple processors operate independently but share the same memory resources; changes in a memory location by one processor are visible to all others.
    * **الشرح:** كل المعالجات شايفة نفس الـ RAM؛ لو واحد عدّل في متغير، الباقي بيشوف التعديل ده فوراً (وده النظام اللي بيشتغل عليه **OpenMP**).
  * **Distributed Memory:** Processors have their own local memory, and access to data in another processor is done via communication.
    * **الشرح:** كل معالج ليه ذاكرته الخاصة مقفولة عليه، ولو معالج عايز بيانات من معالج تاني لازم يبعتله رسالة يطلبها منه (زي نظام MPI).
  * **GPU Programming (CUDA & OpenCL):** CUDA is an API for programming NVIDIA GPU accelerators, while OpenCL is a cross-platform standard for GPUs (NVIDIA, AMD, etc.).
    * **الشرح:** استخدام كارت الشاشة (اللي فيه آلاف الأنوية الصغيرة) في العمليات الحسابية المتكررة، سواء بكود خاص بـ NVIDIA زي CUDA أو كود يشتغل على أي كارت زي OpenCL.

* **Data Dependencies (عوائق التوازي في الحلقات):**
  * **Loop-Carried Dependency:** A situation in loops where an iteration depends on a result from a previous iteration (e.g., `a[i] = a[i-1] + 1`), forcing the loop to run in serial.
    * **الشرح:** لما كل لفة في الـ `for` loop تكون مستنية نتيجة اللفة اللي قبلها، هنا ما ينفعش نشغل اللفات مع بعض بالتوازي وإلا الناتج هيطلع غلط.
  * **Flow Dependency (RAW - Read After Write):** Occurs when an instruction depends on the result of a previous instruction (`A(I+1)` depends on `A(I)`).
    * **الشرح:** عملية بتقرأ قيمة متغير بعد ما عملية تانية تكتبها؛ يعني التانية ما ينفعش تبدأ غير لما الأولى تخلص كتابة الناتج.
  * **Anti-dependency (WAR - Write After Read):** Occurs when an instruction requires a value that is later updated.
    * **الشرح:** عملية محتاجة تقرأ القيمة القديمة لمتغير قبل ما عملية تانية تيجي تمسحها وتكتب مكانها قيمة جديدة.
  * **Output Dependency (WAW - Write After Write):** Occurs when the ordering of instructions affects the final output value of a variable.
    * **الشرح:** عمليتين بيكتبوا في نفس المتغير، فلازم يخلصوا بالترتيب الصح عشان القيمة النهائية اللي تفضل في المتغير متبقاش غلط.

* **OpenMP Execution Model (Fork-Join):**
  * **Definition:** All OpenMP programs begin as a single master thread. When a parallel region is encountered, it divides into multiple concurrent threads (**Fork**), and when finished, they reduce back into a single thread (**Join**).
  * **الشرح:** البرنامج بيبدأ بخيط واحد رئيسي (`Master Thread`) شغال عادي، وأول ما يشوف `#pragma omp parallel` يتفرع لكذا خيط (`Fork`) يشتغلوا مع بعض، ولما يخلصوا يتجمعوا تاني في خيط واحد (`Join`).

* **Cache Coherency & Limitations:**
  * **Definition:** The overhead associated with ensuring that all processors have a current and consistent view of shared variables in their caches, which can stop parallelization from scaling with more processors.
  * **الشرح:** كل ما تزود عدد المتغيرات المشتركة وعدد المعالجات، المعالج بيضيع وقت ومجهود أكبر عشان يحدّث الكاش (Cache) عند كل الأنوية ويضمن إنهم شايفين نفس القيمة، وده عند حد معين بيبطّأ البرنامج بدل ما يسرّعه[cite: 1].

---

## ⚙️ خطوات تفعيل OpenMP على Visual Studio
1. إنشاء مشروع **C++ Empty Project** (أو Win32 Console Application).
2. إضافة ملف `main.cpp` داخل مجلد **Source Files**.
3. كليك يمين على اسم المشروع $\leftarrow$ **Properties** $\leftarrow$ **C/C++** $\leftarrow$ **Language** $\leftarrow$ تغيير **Open MP Support** إلى **Yes (`/openmp`)**[cite: 1].

---

## 💻 أكواد اللاب (Lab Implementations)
1. **`01_hello_parallel.cpp`**: طباعة رقم كل خيط بالتوازي باستخدام `omp_set_num_threads` و `omp_get_thread_num`.
2. **`02_vector_addition.cpp`**: جمع مصفوفتين بتقسيم العناصر يدوياً إلى أجزاء متساوية (**Chunks**) على الخيوط المتاحة[cite: 1].

---

## 💡 ملاحظات وتريكات (Lessons Learned)
* استخدام `private(id)` ضروري جداً لكي لا يكتب خيط فوق رقم خيط آخر داخل المنطقة المتوازية[cite: 1].
* ترتيب طباعة الخيوط في الكونسول يتغير عشوائياً في كل تشغيل لأن الخيوط تتسابق في التنفيذ (Non-deterministic execution).