#include <iostream>
#include <omp.h>
#include <random>
#include <chrono>
#include <ctime>
#include <assert.h>

#include "ProduitMatrices.hpp"

using namespace std;

int main(int argc, char *argv[])
{

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dis(0, 10);

    int size = atoi(argv[1]);

    int *A = new int[size * size];
    int *B = new int[size * size];

    for (int i = 0; i < size * size; i++)
    {
        A[i] = dis(gen);
        B[i] = dis(gen);
    }


    int *Cseq = produit_sequentiel(A, B, size);
    int *C_Strassen_seq = produit_Strassen_seq(A,B,size);

    chrono::time_point<chrono::system_clock> start = chrono::system_clock::now();
    #pragma omp parallel
    {
        #pragma omp single
        {
            int *C_Strassen_rec = produit_Strassen_rec(A,B,size);
            delete[] C_Strassen_rec;
        }
    }
    chrono::time_point<chrono::system_clock> end = chrono::system_clock::now();
    chrono::duration<double> elapsed_seconds = end-start;
    cout << "strassen recursif : \t\t" << elapsed_seconds.count() << endl;

   //afficher(Cseq,size);
   //afficher(C_Strassen_seq,size);


    delete[] A;
    delete[] B;

    return 0;
}
