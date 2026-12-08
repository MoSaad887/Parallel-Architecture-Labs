/*
 * Lab 01 - Example 1: Hello World in Parallel
 * Description: Spawns 4 threads and prints each thread's unique ID.
 */

#include <omp.h>
#include <stdio.h>

int main() {
    int id, nthreads = 4;

     omp_set_num_threads(nthreads);
  
     #pragma omp parallel private(id)
    {
        id = omp_get_thread_num();
        printf("Hello from thread %d\n", id);
    }  //(Join)

    return 0;
}

/*
Sample Output (Order varies per run):
Hello from thread 0
Hello from thread 2
Hello from thread 1
Hello from thread 3
*/