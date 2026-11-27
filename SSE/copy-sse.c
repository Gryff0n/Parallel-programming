/**
 * Copy values from an array to another.
 */
#include <stdio.h>
#include <immintrin.h>
#include <time.h>


static void copy_naif(float* array0, float* array1, int length)
{
  clock_t begin = clock();
  for(int i = 0 ; i < length ; ++i){
    array1[i] = array0[i];
  }
  clock_t end = clock();
  double time_spent = ((double)(end - begin)) / CLOCKS_PER_SEC;
  printf("Time spent (naif): %f\n", time_spent);
}

static void copy_sse(float* array0, float* array1, int length)
{
  clock_t begin = clock();
  int i = 0;

  for(; i < length ; i+=4){
    // Load 4 values from the first array into a SSE register.
    __m128 r0 = _mm_load_ps( &array0[i] );
    // Store the content of the register into the second array.
    _mm_store_ps( &array1[i], r0 );
  }

  for(; i < length ; ++i){
    array1[i] = array0[i];
  }

  clock_t end = clock();
  double time_spent = ((double)(end - begin)) / CLOCKS_PER_SEC;
  printf("Time spent (SSE): %f\n", time_spent);
}

static void print_array(float* array, int length)
{
  for(int i = 0 ; i < length ; ++i){
    printf("%f ", array[i]);
  }
  printf("\n");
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
  float* array2 = _mm_malloc(length * sizeof(float),16);

  for(int i = 0 ; i < length ; ++i){
    array0[i] = (float)i;
  }

  copy_naif(array0, array1, length);
  //print_array(array1, length);

  copy_sse(array0, array2, length);
  //print_array(array2, length);

  _mm_free(array0);
  _mm_free(array1);
  _mm_free(array2);

  return 0;
}
