#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <xmmintrin.h>

#define access(dim,x,y) x*dim+y

void naive_mul(float *A, float *B, float *res, size_t dim) {
  clock_t begin = clock();
  for(int i=0 ; i<dim ; i++) {
    for(int j=0; j<dim ; j++) {
      float r=0;
      for(int k=0 ; k<dim; k++) {
        r += A[access(dim,i,k)] * B[access(dim, k, j)];
      }
      res[access(dim,i,j)] = r;
    }
  }
  clock_t end = clock();
  double time_spent = ((double)(end - begin)) / CLOCKS_PER_SEC;
  printf("Time spent (naif): %f\n", time_spent);
}

void naive_mul_cont(float *A, float *B, float *res, size_t dim) {
  clock_t begin = clock();
  for(int i=0 ; i<dim ; i++) {
    for(int k=0; k<dim ; k++) {
      float a = A[access(dim,i,k)];
      for(int j=0 ; j<dim; j++) {
        res[access(dim,i,j)] +=  a * B[access(dim, k, j)];
      }
    }
  }
  clock_t end = clock();
  double time_spent = ((double)(end - begin)) / CLOCKS_PER_SEC;
  printf("Time spent (contigu): %f\n", time_spent);
}

void sse_mult(float *A, float *B, float *res, size_t dim) {
  clock_t begin = clock();


    for (int i = 0; i < dim; i++) {
        for (int k = 0; k < dim; k++) {
            __m128 a = _mm_set1_ps(A[access(dim, i, k)]);      
            int j = 0;
            for (; j <= dim - 4; j += 4) {
                float* ptr_res = &res[access(dim, i, j)];
                __m128 res = _mm_load_ps(ptr_res);
                res = _mm_add_ps(res, _mm_mul_ps(a,_mm_load_ps(&B[access(dim, k, j)])));
                _mm_store_ps(ptr_res, res);
            }
            float fah = A[access(dim, i, k)];
            for (; j < dim; j++) {
                res[access(dim, i, j)] += fah * B[access(dim, k, j)];
            }
        }
    }


  clock_t end = clock();
  double time_spent = ((double)(end - begin)) / CLOCKS_PER_SEC;
  printf("Time spent (sse): %f\n", time_spent);
}

void check(float *A, float *B, float *res, size_t dim) {
  float *exp = calloc(dim * dim, sizeof(float));

  naive_mul(A, B, exp, dim);

  for (size_t i = 0; i < dim * dim; i++) {
    if (exp[i] != res[i]) {
      printf("Value at %lu differs: %f\n", i, exp[i] - res[i]);
    }
  }

  free(exp);
}

int main() {
  size_t dim = 1024;

  float *A = malloc(dim * dim * sizeof(float));
  float *B = malloc(dim * dim * sizeof(float));
  float *C = calloc(dim * dim, sizeof(float));
  float *C2 = calloc(dim * dim, sizeof(float));

  for (size_t i = 0; i < dim * dim; i++) {
    A[i] = rand() % 5;
    B[i] = rand() % 5;
  }

  // your code or function here

  naive_mul_cont(A,B,C,dim);

  sse_mult(A,B,C2,dim);



// you can activate check by adding -DCHECK_MUL to your command line
#ifdef CHECK_MUL
  check(A, B, C, dim);
  check(A, B, C2, dim);
#endif

  free(A);
  free(B);
  free(C);

  return 0;
}
