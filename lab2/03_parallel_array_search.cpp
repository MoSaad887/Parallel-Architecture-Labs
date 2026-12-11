/*
 * Lab 02 - Example 3: Parallel Array Search (Lab Exercise)
 * Description: Initializes an array of N random integers in [1, 100] and
 * searches in parallel for all occurrences of target value 94 using dynamic scheduling.
 */

#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1000
#define CHUNK 50
#define TARGET 94

int main() {
    int arr[N];
    int id, i;

    srand((unsigned int)time(NULL));

    // تهيئة المصفوفة بقيم عشوائية من 1 إلى 100
    for (i = 0; i < N; i++) {
        arr[i] = rand() % 100 + 1;
    }

    #pragma omp parallel private(id, i)
    {
        id = omp_get_thread_num();

        #pragma omp for schedule(dynamic, CHUNK)
        for (i = 0; i < N; i++) {
            if (arr[i] == TARGET) {
                printf("found in arr[%d] by thread %d\n", i, id);
            }
        }
    }

    return 0;
}
