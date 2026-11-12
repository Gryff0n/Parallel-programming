#include <iostream>
#include <omp.h>
using namespace std;

#define TOTAL 2000000

int main(int, char *[])
{
  int pass=0, cur;
  double start = omp_get_wtime();
///////////////////// MODIFIER A PARTIR D'ICI UNIQUEMENT /////////////////////
  #pragma omp parallel
  {
    int myCur;
    int passLocal = 0;
    int rank = omp_get_thread_num();
    int numThreads = omp_get_num_threads();

    for(int i=rank; i<TOTAL; i+= numThreads) {
        myCur=i;
        while (myCur>1)
          myCur=myCur%2?3*myCur+1:myCur/2;
        passLocal++;
    }
    #pragma omp atomic
      pass+=passLocal;

  }
///////////////////// MODIFIER JUSQU'ICI UNIQUEMENT /////////////////////
  double end = omp_get_wtime();
  cout << pass << " out of " << TOTAL << "! (delta=" << TOTAL-pass << ")" << endl;
  cout << "ellapsed time: " << (end-start)*1000 << "ms" << endl;
}
