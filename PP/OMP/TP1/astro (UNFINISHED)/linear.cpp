#include <iostream>
#include <omp.h>
#include <stdlib.h>
#define cimg_display 0
#define cimg_plugin "fits.h"
#include "CImg.h"
using namespace cimg_library;
using namespace std;

int main(int, char *argv[]) {
  CImg<short> astro(argv[1]);
  CImg<unsigned char> resca(astro.width(), astro.height(), 1, 1, 0);
  short amin = 32767, amax = 0;
  int i, j;
  int iterations = atoi(argv[2]);

  double start = omp_get_wtime();

  for (int k = 0; k < iterations; k++) {
    ///////////////////// MODIFIER A PARTIR D'ICI UNIQUEMENT /////////////////
    #pragma omp parallel
    {
      int rank = omp_get_thread_num();
      int numThreads = omp_get_num_threads();
      short locMin = amin;
      short locMax = amax;
      for (j = rank; j < astro.height(); j+= numThreads)
      {
        for (i = rank; i < astro.width(); i+= numThreads)
        {
          locMin = min(locMin, astro(i, j));
          locMax = max(locMax, astro(i, j));
        }
      }
      #pragma omp critical
      amin = min(amin,locMin);
      #pragma omp critical
      amax = max(amax,locMax);
    }

     int arange = amax - amin;

    #pragma omp parallel
    // A FINIR
    {
      int rank = omp_get_thread_num();
      int numThreads = omp_get_num_threads();
      for (j = rank; j < astro.height(); j+=numThreads)
          for (i = rank; i < astro.width(); i+=numThreads) {
            #pragma omp critical
            resca(i, j) = (short)(((int)astro(i, j) - amin) * 255 / arange);
          }
    }
   ///////////////////// MODIFIER JUSQU'ICI UNIQUEMENT /////////////////////
 }
  double end = omp_get_wtime();
  cout << (end - start) / iterations << endl;
  resca.save_pnm("/tmp/resca.pgm");
  return 0;
}
