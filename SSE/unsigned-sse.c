/**
 * Copy values from an array to another.
 */
#include <stdio.h>
#include <immintrin.h>
#include <stdlib.h>
#include <time.h>

static unsigned short* addVector_naif(unsigned short* vector0, unsigned short* vector1, int length)
{
  unsigned short* sum = malloc(length * sizeof(unsigned short));
  for(int i = 0 ; i < length ; i++){
    sum[i] = vector0[i] + vector1[i];
  }
  return sum;
}

static unsigned short* addVector_sse(unsigned short* vector0, unsigned short* vector1, int length)
{
  unsigned short* array = _mm_malloc(length * sizeof(unsigned short),16);
  int i = 0;
  __m128i r0 = _mm_setzero_si128();

  for(; i < length ; i+=8){
    r0 = _mm_add_epi16(_mm_load_si128((__m128i*) &vector0[i]), _mm_load_si128((__m128i*) &vector1[i]));
    _mm_store_si128((__m128i*) &array[i], r0);
  }

  for(; i < length ; i++){
    array[i] = vector0[i] + vector1[i];
  }

  return array;
}

int main(int argc, char *argv[])
{

  if(argc != 2){
    printf("Usage: %s <length>\n", argv[0]);
    return 1;
  }

  srand( time( NULL ) );

  int length = atoi(argv[1]);

  // Static arrays are stored into the stack thus we need to add an alignment attribute to tell the compiler to correctly align both arrays.
  unsigned short* array0 = _mm_malloc(length * sizeof(unsigned short),16);
  unsigned short* array1 = _mm_malloc(length * sizeof(unsigned short),16);

  for(int i = 0 ; i < length ; ++i){
    array0[i] = rand() % 10;
    array1[i] = rand() % 10;
  }

  unsigned short* result_naif = addVector_naif(array0, array1, length);
  printf("Vector (naif): ");
  for(int i = 0 ; i < length ; ++i) printf("%hu ", result_naif[i]);
  printf("\n");

  unsigned short* result_sse = addVector_sse(array0, array1, length);
  printf("Vector (sse): ");
  for(int i = 0 ; i < length ; ++i) printf("%hu ", result_sse[i]);
  printf("\n");

  _mm_free(result_naif);
  _mm_free(result_sse);
  _mm_free(array0);
  _mm_free(array1);

  return 0;
}
