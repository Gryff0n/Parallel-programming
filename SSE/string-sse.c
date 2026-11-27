/**
 * Copy values from an array to another.
 */
#include <stdio.h>
#include <immintrin.h>
#include <stdlib.h>
#include <time.h>
#include <stdint.h>
#include <string.h>

static void Screamer_naif(char* s, int length)
{
  for(int i=0; i<length; i++) {
    uint64_t mask0 = ( s[i] < 'a' || s[i] > 'z' ) - 1;
    uint64_t mask1 = 32 & mask0;
    s[i] = s[i] & ~mask1;
  }
}

static void Screamer_sse(char* s, int length)
{

  //A FAIRE
  __mm128i pgt = __mm_cmpgt_epi8()

  for(int i=0; i<length; i++) {
    uint64_t mask0 = ( s[i] < 'a' || s[i] > 'z' ) - 1;
    uint64_t mask1 = 32 & mask0;
    s[i] = s[i] & ~mask1;
  }
}



int main(int argc, char *argv[])
{

  if(argc != 2){
    printf("Usage: %s <length>\n", argv[0]);
    return 1;
  }

  srand( time( NULL ) );

  int length = strlen(argv[1]);

  char* string = _mm_malloc(length * sizeof(char),16);
  //char* string_bis = _mm_malloc(length * sizeof(char),16);

  strcpy(string, argv[1]);
  //string_bis = argv[1];

  Screamer_naif(string, length);
  printf("Vector (naif): ");
  printf("%s ", string);
  printf("\n");

  //Screamer_sse(string_bis, length);
  //printf("Vector (sse): ");
  //printf("%s ", string_bis);
  //printf("\n");

  _mm_free(string);
  //_mm_free(string_bis);
  return 0;
}
