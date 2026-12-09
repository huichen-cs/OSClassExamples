/**
 * Using a few tools to get a little more insights into memory
 * usage of a program, e.g.,
 *  ps -o size,rss YOUR_PID
 *  pmap -d YOUR_PID
 *  ps -o min_flt,maj_flt YOUR_PID
 *  top -d 1
 */
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <sys/time.h>
#include <sys/user.h>
#include <unistd.h>

#define array(r, c) *(array + r * ncols + c)
static void print_page_fault_stat(int pid);

int main(int argc, char *argv[]) {
  int pagesize = sysconf(_SC_PAGESIZE);
  int nrows = pagesize / sizeof(int), ncols = pagesize / sizeof(int);
  int size;
  int *array;

  printf("this process: pid = %d\n", getpid());
  printf("array size: nrows = %d ncols = %d\n", nrows, ncols);
  size = nrows * ncols * sizeof(int);
  array = (int *)malloc(size);
  if (NULL == array) {
    perror("malloc");
    exit(EXIT_FAILURE);
  }
  printf("allocated: %d bytes or %d pages\n", size, size/pagesize);

  for (int j = 0; j < ncols; j++) {
    for (int i = 0; i < nrows; i++) {
      array(i, j) = 0;
    }
  }

  free(array);

  print_page_fault_stat(getpid());

  return 0;
}

void print_page_fault_stat(int pid) {
  char buf[1024];
  snprintf(buf, sizeof(buf), "/proc/%d/stat", pid);

  FILE *fd = fopen(buf, "rt");
  if (NULL == fd) {
    perror("fopen");
    exit(EXIT_FAILURE);
  }

  if (NULL == fgets(buf, sizeof(buf), fd)) {
    fprintf(stderr, "failed to read process stat\n");
    exit(EXIT_FAILURE);
  }

  int fields = 0, i = 0;
  const int PAGE_FAULT_POS = 9;
  while (buf[i] != '\0' && i < sizeof(buf)) {
    if (buf[i] == ' ')
      fields++;
    i++;
    if (fields >= PAGE_FAULT_POS)
      break;
  }

  int minflt, cminflt, majflt, cmajflt;
  if (fields == PAGE_FAULT_POS) {
    sscanf(buf + i, "%d %d %d %d", &minflt, &cminflt, &majflt, &cmajflt);
    printf("minor faults              = %d\n"
           "minor faults (with child) = %d\n"
           "major                     = %d\n"
           "major faults (with child) = %d\n",
           minflt, cminflt, majflt, cmajflt);
  }

  fclose(fd);
}
