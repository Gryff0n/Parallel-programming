/**
 * Copy values from an array to another.
 */
#include <stdio.h>
#include <immintrin.h>
#include <time.h>

static float sum_naif(float* array0, int length)
{
  clock_t begin = clock();

  float sum = 0;
  for(int i = 0 ; i < length ; ++i){
    sum += array0[i];
  }
  clock_t end = clock();
  double time_spent = ((double)(end - begin)) / CLOCKS_PER_SEC;
  printf("Time spent (naif): %f\n", time_spent);
  return sum;
}

static float sum_sse(float* array0, int length)
{
  clock_t begin = clock();
  float* array = _mm_malloc(4 * sizeof(float),16);
  int i = 0;
  __m128 r0 = _mm_setzero_ps();

  for(; i < length ; i+=4){
    r0 = _mm_add_ps(r0, _mm_load_ps( &array0[i]));
  }
  _mm_store_ps(array, r0);

  float sum = 0;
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
  float* array0 = _mm_malloc(length * sizeof(float),16);

  for(int i = 0 ; i < length ; ++i){
    array0[i] = rand() % 10;
  }

  printf("Sum (naif): %f\n", sum_naif(array0, length));
  printf("Sum (SSE): %f\n", sum_sse(array0, length));

  _mm_free(array0);

  return 0;
}
