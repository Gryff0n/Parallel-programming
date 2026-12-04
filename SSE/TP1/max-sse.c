/**
 * Copy values from an array to another.
 */
#include <stdio.h>
#include <immintrin.h>
#include <time.h>
#include <math.h>

static float max_naif(float* array0, int length)
{
  clock_t begin = clock();

  float max = array0[0];
  for(int i = 1 ; i < length ; ++i){
    float temp = array0[i];
    max = fmaxf(max, temp);
  }
  clock_t end = clock();
  double time_spent = ((double)(end - begin)) / CLOCKS_PER_SEC;
  printf("Time spent (naif): %f\n", time_spent);
  return max;
}

static float max_sse(float* array0, int length)
{
  clock_t begin = clock();
  float* array = _mm_malloc(4 * sizeof(float),16);
  int i = 0;
  __m128 r0;

  for(; i < length ; i+=4){
    r0 = _mm_max_ps(r0, _mm_load_ps( &array0[i]));
  }
  _mm_store_ps(array, r0);

  float max;
  for(int j = 0 ; j < 4 ; ++j){
    max = fmaxf(max, array[j]);
  }

  clock_t end = clock();
  double time_spent = ((double)(end - begin)) / CLOCKS_PER_SEC;
  printf("Time spent (SSE): %f\n", time_spent);
  _mm_free(array);
  return max;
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
  float* array1 = _mm_malloc(length * sizeof(float),16);

  for(int i = 0 ; i < length ; ++i){
    array0[i] = rand() % 100;
    array1[i] = rand() % 100;
  }

  printf("Max (naif): %f\n", max_naif(array0, length));
  printf("Max (SSE): %f\n", max_sse(array1, length));

  _mm_free(array0);
  _mm_free(array1);

  return 0;
}
