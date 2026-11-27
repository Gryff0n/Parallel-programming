/**
 * Copy values from an array to another.
 */
#include <stdio.h>
#include <immintrin.h>
#include <time.h>

static double scalaire_naif(double* vector0, double* vector1, int length)
{
  clock_t begin = clock();

  double sum = 0;
  for(int i = 0 ; i < length ; ++i){
    sum += vector0[i] * vector1[i];
  }
  clock_t end = clock();
  double time_spent = ((double)(end - begin)) / CLOCKS_PER_SEC;
  printf("Time spent (naif): %f\n", time_spent);
  return sum;
}

static double scalaire_sse(double* vector0, double* vector1, int length)
{
  clock_t begin = clock();
  double* array = _mm_malloc(4 * sizeof(double),16);
  int i = 0;
  __m128d r0 = _mm_setzero_pd();

  for(; i < length ; i+=2){
    r0 = _mm_add_pd(r0, _mm_mul_pd(_mm_load_pd(&vector0[i]), _mm_load_pd(&vector1[i])));
  }
  _mm_store_pd(array, r0);

  double sum = 0;
  for(int j = 0 ; j < 4 ; ++j){
    sum += array[j];
  }

  clock_t end = clock();
  double time_spent = ((double)(end - begin)) / CLOCKS_PER_SEC;
  printf("Time spent (SSE): %f\n", time_spent);
  _mm_free(array);
  return sum;
}

int main(int argc, char *argv[])
{

  if(argc != 2){
    printf("Usage: %s <length>\n", argv[0]);
    return 1;
  }

  int length = atoi(argv[1]);

  // Static arrays are stored into the stack thus we need to add an alignment attribute to tell the compiler to correctly align both arrays.
  double* array0 = _mm_malloc(length * sizeof(double),16);
  double* array1 = _mm_malloc(length * sizeof(double),16);

  for(int i = 0 ; i < length ; ++i){
    array0[i] = rand() % 10;
    array1[i] = rand() % 10;
  }

  printf("Scalar (naif): %f\n", scalaire_naif(array0, array1, length));
  printf("Scalar (SSE): %f\n", scalaire_sse(array0, array1, length));

  _mm_free(array0);
  _mm_free(array1);

  return 0;
}
