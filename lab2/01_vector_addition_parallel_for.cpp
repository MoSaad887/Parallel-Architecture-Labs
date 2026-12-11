/*
 * Lab 02 - Example 1: Parallel Vector Addition Using Parallel For
 * Description: Adds two arrays of size N using #pragma omp for with
 * dynamic scheduling instead of manual chunk calculations.
 */

#include <omp.h>
#include <stdio.h>
#include <stdlib.h>

#define CHUNKSIZE 10
#define N 100

int main(int argc, char* argv[]) {
    int nthreads, tid, i, chunk;
    float a[N], b[N], c[N];

    // تهيئة المصفوفات بقيم ابتدائية
    for (i = 0; i < N; i++)
        a[i] = b[i] = i * 1.0f;

    chunk = CHUNKSIZE;

    #pragma omp parallel shared(a, b, c, nthreads, chunk) private(i, tid)
    {
        tid = omp_get_thread_num();
        if (tid == 0) {
            nthreads = omp_get_num_threads();
            printf("Number of threads = %d\n", nthreads);
        }
        printf("Thread %d starting...\n", tid);

        // توزيع اللفات تلقائياً باستخدام schedule(guided, chunk)
        #pragma omp for schedule(guided, chunk)
        for (i = 0; i < N; i++) {
            c[i] = a[i] + b[i];
            printf("Thread %d: c[%d] = %.1f\n", tid, i, c[i]);
        }
    } // Implicit barrier at end of parallel region

    return 0;
}
