#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static float *alloc_matrix(int n) {
  float *ptr = (float *)malloc((size_t)n * (size_t)n * sizeof(float));
  if (!ptr) {
    perror("malloc");
    exit(1);
  }
  return ptr;
}

static void fill_random(float *m, int n) {
  for (int i = 0; i < n * n; i++)
    m[i] = (float)rand() / (float)RAND_MAX;
}

static void matmul(const float *a, const float *b, float *c, int n) {
  for (int i = 0; i < n; i++) {
    const float *row_a = a + (size_t)i * n;
    float *row_c = c + (size_t)i * n;
    for (int j = 0; j < n; j++) {
      const float *col_b = b + j;
      float sum = 0.0f;
      for (int k = 0; k < n; k++)
        sum += row_a[k] * col_b[(size_t)k * n];
      row_c[j] = sum;
    }
  }
}

static float checksum(const float *m, int n) {
  float acc = 0.0f;
  for (int i = 0; i < n * n; i++)
    acc += m[i];
  return acc;
}

int main(void) {
  const int n = 256;
  srand((unsigned int)time(NULL));

  float *a = alloc_matrix(n);
  float *b = alloc_matrix(n);
  float *c = alloc_matrix(n);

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
