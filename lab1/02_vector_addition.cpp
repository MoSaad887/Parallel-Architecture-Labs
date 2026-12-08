/*
 * Lab 01 - Example 2: Parallel Vector Addition (Manual Chunking)
 * Description: Adds two arrays of size N by manually dividing iterations
 * into equal chunks across available threads.
 */

#include <omp.h>
#include <stdio.h>
#include <stdlib.h>

#define N 100

int main(int argc, char* argv[]) {
    int nthreads, tid, i;
    int a[N], b[N], c[N];

    // تهيئة المصفوفات بقيم ابتدائية
    for (i = 0; i < N; i++)
        a[i] = b[i] = i;

    #pragma omp parallel private(i, tid)
    {
        nthreads = omp_get_num_threads();
        tid = omp_get_thread_num();

        if (tid == 0)
            printf("Number of threads = %d\n", nthreads);

        printf("Thread %d starting...\n", tid);

        // حساب بداية ونهاية الجزء (Chunk) الخاص بكل خيط يدوياً
        for (i = tid * (N / nthreads); i < (tid + 1) * (N / nthreads); i++) {
            c[i] = a[i] + b[i];
            printf("Thread %d: c[%d]= %d\n", tid, i, c[i]);
        }
    }

    return 0;
}