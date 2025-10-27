#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>






int main(int argc, char **argv) {
  struct timespec t1, t2;
  if (argc != 3) {
    printf("Usage: ./tlb NUM_PAGES NUM_TRIALS\n");
    exit(1);
  }
  
  long num_pages = atol(argv[1]);
  int trials = atoi(argv[2]);
  long page_size = sysconf(_SC_PAGESIZE);
  
  printf("Page Size: %ld, Num Pages: %ld, Trials: %d\n", page_size, num_pages, trials);
  
  void *memptr;
  if (posix_memalign(&memptr, page_size, num_pages * page_size) != 0) {
    printf("Error allocating memory\n");
    exit(1);
  }
  
  long jump = page_size / sizeof(int);  // Use long to avoid overflow
  int *array = (int*) memptr;
  
  // CRITICAL: Initialize the array with non-zero values
  for (long i = 0; i < num_pages; i++) {
    array[i * jump] = i + 1;
  }
  
  volatile int dummy = 0;
  clock_gettime(CLOCK_MONOTONIC, &t1);
  
  // Use long for loop variables to avoid overflow
  for (int t = 0; t < trials; t++) {
    for (long i = 0; i < num_pages; i++) {
      dummy += array[i * jump];
    }
  }
  
  clock_gettime(CLOCK_MONOTONIC, &t2);
  
  long long time = (t2.tv_sec - t1.tv_sec) * 1000000000LL + (t2.tv_nsec - t1.tv_nsec);
  double avg_time = (double) time / (trials * num_pages);
  
  printf("Time: %lld,\tAvg Time: %.2f ns\nDummy: %d\n", time, avg_time, dummy);
  
  free(memptr);
  return 0;
}
