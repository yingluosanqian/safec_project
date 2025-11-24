#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static double *alloc_matrix(int n) {
  double *ptr = (double *)malloc((size_t)n * (size_t)n * sizeof(double));
  if (!ptr) {
    perror("malloc");
    exit(1);
  }
  return ptr;
}

static void fill_random(double *m, int n) {
  for (int i = 0; i < n * n; i++)
    m[i] = (double)rand() / (double)RAND_MAX;
}

static void matmul(const double *a, const double *b, double *c, int n) {
  for (int i = 0; i < n; i++) {
    const double *row_a = a + (size_t)i * n;
    double *row_c = c + (size_t)i * n;
    for (int j = 0; j < n; j++) {
      const double *col_b = b + j;
      double sum = 0.0f;
      for (int k = 0; k < n; k++)
        sum += row_a[k] * col_b[(size_t)k * n];
      row_c[j] = sum;
    }
  }
}

static double checksum(const double *m, int n) {
  double acc = 0.0f;
  for (int i = 0; i < n * n; i++)
    acc += m[i];
  return acc;
}

int main(void) {
  const int n = 256;
  srand((unsigned int)time(NULL));

  double *a = alloc_matrix(n);
  double *b = alloc_matrix(n);
  double *c = alloc_matrix(n);

  fill_random(a, n);
  fill_random(b, n);

  clock_t start = clock();
  matmul(a, b, c, n);
  clock_t end = clock();

  double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
  printf("matmul %dx%d completed in %.3f seconds (checksum %.5f)\n", n, n,
         elapsed, checksum(c, n));

  free(a);
  free(b);
  free(c);
  return 0;
}
