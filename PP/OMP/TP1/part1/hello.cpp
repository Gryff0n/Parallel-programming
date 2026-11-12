#include <iostream>
#include <omp.h>
using namespace std;

int main(int, char *[])
{
  #pragma omp parallel
  {
    string rank = to_string(omp_get_thread_num()) + "/" + to_string(omp_get_num_threads());
    #pragma omp critical
      cout << "Bonjour " << rank << endl;
    #pragma omp single
      cout << "Nous sommes " << omp_get_num_threads() << " threads dans cette équipe et je suis " << rank << endl;
    #pragma omp single
      cout << "Ceci est la fin du tp et je suis " << rank << endl;
    #pragma omp barrier
    #pragma omp critical
      cout << "Au revoir " << rank << endl;
  }
}
