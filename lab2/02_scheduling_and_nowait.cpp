/*
 * Lab 02 - Example 2: Scheduling Policies (Static, Dynamic, Guided) & nowait
 * Description: Compares how static, dynamic, and guided schedules distribute
 * 16 iterations across 4 threads, and demonstrates master, barrier, and nowait.
 */

#include <omp.h>
#include <stdio.h>

#define N 16

int main() {
    int i;
    omp_set_num_threads(4);

    printf("=== 1) schedule(static) ===\n");
    #pragma omp parallel for schedule(static)
    for (i = 0; i < N; i++) {
        printf("static  | iter %2d -> thread %d\n", i, omp_get_thread_num());
    }

    printf("\n=== 2) schedule(static, 2) ===\n");
    #pragma omp parallel for schedule(static, 2)
    for (i = 0; i < N; i++) {
        printf("static,2| iter %2d -> thread %d\n", i, omp_get_thread_num());
    }

    printf("\n=== 3) schedule(dynamic, 2) ===\n");
    #pragma omp parallel for schedule(dynamic, 2)
    for (i = 0; i < N; i++) {
        printf("dynamic | iter %2d -> thread %d\n", i, omp_get_thread_num());
    }

    printf("\n=== 4) schedule(guided) ===\n");
    #pragma omp parallel for schedule(guided)
    for (i = 0; i < N; i++) {
        printf("guided  | iter %2d -> thread %d\n", i, omp_get_thread_num());
    }

    printf("\n=== 5) nowait, master & barrier ===\n");
    #pragma omp parallel private(i)
    {
        #pragma omp master
        {
            printf("[master] Active threads inside parallel region = %d\n",
                   omp_get_num_threads());
        }
        #pragma omp barrier

        #pragma omp for nowait
        for (i = 0; i < 8; i++) {
            printf("nowait loop | iter %d -> thread %d\n", i, omp_get_thread_num());
        }

        // كل thread يخلص حصته يدخل هنا فوراً بدون انتظار باقي الـ threads
        printf("Thread %d continued past loop without waiting!\n",
               omp_get_thread_num());
    }

    return 0;
}
