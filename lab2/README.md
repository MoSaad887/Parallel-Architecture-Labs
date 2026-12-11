# Lab 02: OpenMP `parallel for`, Scheduling & Synchronization

## 📌 المفاهيم الأساسية (Key Concepts & Definitions)

* **Work-Sharing Loop (`#pragma omp for` / `#pragma omp parallel for`):**
  * **Definition:** A work-sharing construct that automatically distributes loop iterations across the team of threads inside a parallel region, removing the need for manual chunk calculations and divisibility constraints.
  * **الشرح:** بدل ما تحسب بداية ونهاية الجزء (`Chunk`) لكل thread بإيدك زي Lab 1 وتضطر إن حجم المصفوفة يقبل القسمة على عدد الـ threads، التوجيه `#pragma omp for` بيوزّع لفات الـ `for` loop أوتوماتيك على كل الـ threads الموجودة.

* **Loop Scheduling (`schedule(type [, chunk])`):**
  * **Default / Static (`schedule(static)` / `schedule(static, n)`):**
    * **Definition:** Iterations are divided into blocks and assigned statically to threads at loop entry with zero inter-thread communication during execution.
    * **الشرح:** كل thread بيعرف لفاته من الأول قبل ما الـ loop يبدأ (بلوك واحد كبير لكل thread في الـ default، أو بلوكات بحجم `n` بالدور). ميزته إنه سريع ومفيش فيه overhead تواصل، لكن عيبه إن لو فيه لفات بتاخد وقت أطول من غيرها، في threads هتخلص بدري وتفضل فاضية (**IDLE**) مستنية الباقي.
  * **Dynamic (`schedule(dynamic)` / `schedule(dynamic, n)`):**
    * **Definition:** Each thread dynamically requests the next unassigned chunk (default `n = 1`) as soon as it finishes its current chunk, preventing idle threads when workloads vary.
    * **الشرح:** كل thread بياخد chunk يخلصه وبعدين يرجع يطلب الـ chunk اللي عليه الدور. ده بيحل مشكلة عدم توازن الشغل (**Load Imbalance**)، لكن فيه **overhead تواصل وتزامن** مع كل طلب؛ عشان كده لو `chunk = 1` بيبقى تقيل شوية، وتكبير الـ `chunk` (مثلاً `10` أو `50`) بيدّي توازن أحسن بين توزيع الحمل وتقليل الـ overhead.
  * **Guided (`schedule(guided)` / `schedule(guided, min_chunk)`):**
    * **Definition:** Similar to dynamic scheduling, except the chunk size starts large and decreases dynamically as remaining iterations shrink.
    * **الشرح:** شبيه بالـ `dynamic`، بس بيبدأ بـ chunks كبيرة عشان يقلل الـ overhead في البداية، وبعدين يصغّر حجم الـ chunks تدريجياً كل ما الـ loop يقرب يخلص عشان يظبط التوازن في النهاية.

* **Synchronization & `nowait`:**
  * **Implicit Barrier:** Every `#pragma omp for` has an automatic barrier at the end of the loop where all threads wait until the slowest thread finishes.
    * **الشرح:** في نهاية كل `#pragma omp for` الـ threads بتستنى بعضها أوتوماتيك قبل ما تكمل أي كود بعد الـ loop.
  * **`nowait` Clause (`#pragma omp for nowait`):**
    * **Definition:** Disables the implicit barrier at the end of a `for` construct so faster threads can proceed immediately to subsequent independent work within the parallel region.
    * **الشرح:** لو الكود اللي بعد الـ loop جوه نفس الـ `parallel` region مش معتمد على إن كل الـ threads خلصت الـ loop، بتحط `nowait` عشان الـ thread اللي يخلص بدري يكمل شغله علطول من غير ما يقف مستني. *(ملحوظة: الـ `#pragma omp parallel` الخارجية لسه ليها barrier في نهايتها).*

* **Additional OpenMP Functions & Directives (Appendix):**
  * **`omp_set_num_threads(n)`:** Called *before* `#pragma omp parallel` to set the desired number of threads (default = number of logical CPUs).
  * **`omp_get_num_threads()`:** Returns the active thread count inside a parallel region; **outside** a parallel region it always returns `1`.
  * **`omp_get_thread_num()`:** Returns the current thread's ID (`0` outside a parallel region).
  * **`#pragma omp master`:** Restricts a block of code to execute **only on the master thread (thread 0)**; other threads skip it with **no implied barrier**.
  * **`#pragma omp barrier`:** Explicit synchronization point forcing all threads in the team to wait until every thread reaches it.

---

## ⚙️ تشغيل الكود (Compile & Run with MSVC)
```powershell
cl /openmp 01_vector_addition_parallel_for.cpp
.\01_vector_addition_parallel_for.exe
```

---

## 💻 أكواد اللاب (Lab Implementations)
1. **`01_vector_addition_parallel_for.cpp`**: جمع مصفوفتين باستخدام `#pragma omp for schedule(dynamic, chunk)`.
2. **`02_scheduling_and_nowait.cpp`**: مقارنة عملية بين `static` و`dynamic` و`guided` مع حمل غير متساوي، وتوضيح `nowait` و`#pragma omp master`.
3. **`03_parallel_array_search.cpp`**: تمرين البحث المتوازي في مصفوفة عشوائية (`N = 1000`) عن القيمة `94` باستخدام `schedule(dynamic, 50)`.

---

## 💡 ملاحظات وتريكات (Lessons Learned)
* في MSVC مع `/openmp` (OpenMP 2.0)، متغير عدّاد الـ `for` لازم يكون `int` مُعرَّف بوضوح (ومفيش داعي لعدم تعريفه أو إعادة تعريفه بشكل متعارض مع `private(i)`).
* في تمرين البحث (`Slide 51`)، الكود في السلايد كان فاصل جزء `#pragma omp parallel` فوق `main()` كـ snippet للتوضيح؛ في التطبيق الفعلي لازم يتحط **جوه `main()` بعد تهيئة المصفوفة `arr`**.
* اختيار `schedule` الصح بيعتمد على طبيعة اللوب: `static` للشغل المتساوي، و`dynamic` أو `guided` لما وقت اللفات يكون متفاوت.
