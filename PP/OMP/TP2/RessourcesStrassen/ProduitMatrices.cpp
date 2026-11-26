#include "ProduitMatrices.hpp"

using namespace std;

void afficher(int *M, int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            cout << M[i * n + j] << " ";
        cout << endl;
    }
    cout << endl;
}

void extraction(int *M, int **M11, int **M12, int **M21, int **M22, int n)
{
    (*M11) = extraction11(M, n);
    (*M12) = extraction12(M, n);
    (*M21) = extraction21(M, n);
    (*M22) = extraction22(M, n);
}

int *rassemblement(int *M11, int *M12, int *M21, int *M22, int n)
{
    int *M = new int[2 * n * 2 * n];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
        {
            M[i * 2 * n + j] = M11[i * n + j];
            M[i * 2 * n + j + n] = M12[i * n + j];
            M[(i + n) * 2 * n + j] = M21[i * n + j];
            M[(i + n) * 2 * n + j + n] = M22[i * n + j];
        }
    return M;
}

int *extraction11(int *M, int n)
{
    assert(n % 2 == 0);
    int nd = n / 2;
    int *M11 = new int[nd * nd];

    for (int i = 0; i < nd; i++)
        for (int j = 0; j < nd; j++)
            M11[i * nd + j] = M[i * n + j];
    return M11;
}
int *extraction12(int *M, int n)
{
    assert(n % 2 == 0);
    int nd = n / 2;
    int *M12 = new int[nd * nd];

    for (int i = 0; i < nd; i++)
        for (int j = 0; j < nd; j++)
            M12[i * nd + j] = M[i * n + (j + nd)];
    return M12;
}
int *extraction21(int *M, int n)
{
    assert(n % 2 == 0);
    int nd = n / 2;
    int *M21 = new int[nd * nd];

    for (int i = 0; i < nd; i++)
        for (int j = 0; j < nd; j++)
            M21[i * nd + j] = M[(i + nd) * n + j];
    return M21;
}
int *extraction22(int *M, int n)
{
    assert(n % 2 == 0);
    int nd = n / 2;
    int *M22 = new int[nd * nd];

    for (int i = 0; i < nd; i++)
        for (int j = 0; j < nd; j++)
            M22[i * nd + j] = M[(i + nd) * n + j + nd];
    return M22;
}
bool compare(int *M1, int *M2, int n)
{
    bool v_f = true;
    for (int i = 0; i < n * n; i++)
        if (M1[i] != M2[i])
        {
            v_f = false;
            break;
        }
    return v_f;
}

int *produit_sequentiel(int *A, int *B, int size)
{
    int *C = new int[size * size]();
    chrono::time_point<chrono::system_clock> start = chrono::system_clock::now();
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            for (int k = 0; k < size; k++)
                C[i * size + j] += A[i * size + k] * B[k * size + j];
    chrono::time_point<chrono::system_clock> end = chrono::system_clock::now();
    chrono::duration<double> elapsed_seconds = end-start;
    cout << "séquentiel : \t\t" << elapsed_seconds.count() << endl;
    return C;
}
int *produit_sequentiel_sstps(int *A, int *B, int size)
{
    int *C = new int[size * size]();
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            for (int k = 0; k < size; k++)
                C[i * size + j] += A[i * size + k] * B[k * size + j];
    return C;
}


int *somme(int *A, int *B, int n)
{
    int *S = new int[n * n];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            S[i * n + j] = A[i * n + j] + B[i * n + j];
    return S;
}

int *difference(int *A, int *B, int n)
{
    int *D = new int[n * n];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            D[i * n + j] = A[i * n + j] - B[i * n + j];
    return D;
}

int *calcul1(int *T1, int *T2, int *T3, int *T4, int n)
{
    int *S1 = somme(T1, T2, n);
    int *S2 = somme(T3, T4, n);
    int *M = produit_sequentiel_sstps(S1, S2, n);
    delete[] S1;
    delete[] S2;
    return M;
}

int *calcul2(int *T1, int *T2, int *T3, int *T4, int n)
{
    int *D1 = difference(T1, T2, n);
    int *S2 = somme(T3, T4, n);
    int *M = produit_sequentiel_sstps(D1, S2, n);
    delete[] D1;
    delete[] S2;
    return M;
}

int *calcul3(int *T1, int *T2, int *T3, int n)
{
    int *S = somme(T1, T2, n);
    int *M = produit_sequentiel_sstps(S, T3, n);
    delete[] S;
    return M;
}

int *calcul4(int *T1, int *T2, int *T3, int n)
{
    int *D = difference(T2, T3, n);
    int *M = produit_sequentiel_sstps(T1, D, n);
    delete[] D;
    return M;
}


int *calcul1rec(int *T1, int *T2, int *T3, int *T4, int n)
{
    int *S1 = somme(T1, T2, n);
    int *S2 = somme(T3, T4, n);
    int *M = produit_Strassen_rec(S1, S2, n);
    delete[] S1;
    delete[] S2;
    return M;
}

int *calcul2rec(int *T1, int *T2, int *T3, int *T4, int n)
{
    int *D1 = difference(T1, T2, n);
    int *S2 = somme(T3, T4, n);
    int *M = produit_Strassen_rec(D1, S2, n);
    delete[] D1;
    delete[] S2;
    return M;
}

int *calcul3rec(int *T1, int *T2, int *T3, int n)
{
    int *S = somme(T1, T2, n);
    int *M = produit_Strassen_rec(S, T3, n);
    delete[] S;
    return M;
}

int *calcul4rec(int *T1, int *T2, int *T3, int n)
{
    int *D = difference(T2, T3, n);
    int *M = produit_Strassen_rec(T1, D, n);
    delete[] D;
    return M;
}

int *produit_Strassen_seq(int *A, int *B, int n)
{
    assert(n % 2 == 0);


    chrono::time_point<chrono::system_clock> start = chrono::system_clock::now();

   

    int nd = n / 2;
    int *A11, *A12, *A21, *A22, *B11, *B12, *B21, *B22;

    int *C11, *C12, *C21, *C22;

    int *M1, *M2, *M3, *M4, *M5, *M6, *M7;

    C11 = new int[nd * nd];
    C12 = new int[nd * nd];
    C21 = new int[nd * nd];
    C22 = new int[nd * nd];

    extraction(A, &A11, &A12, &A21, &A22, n);

    extraction(B, &B11, &B12, &B21, &B22, n);

    M1 = calcul1(A11, A22, B11, B22, nd);
    M2 = calcul3(A21, A22, B11, nd);
    M3 = calcul4(A11, B12, B22, nd);
    M4 = calcul4(A22, B21, B11, nd);
    M5 = calcul3(A11, A12, B22, nd);
    M6 = calcul2(A21, A11, B11, B12, nd);
    M7 = calcul2(A12, A22, B21, B22, nd);


    for (int i = 0; i < nd; i++)
        for (int j = 0; j < nd; j++) {
            C11[i * nd + j] = M1[i * nd + j] + M4[i * nd + j] - M5[i * nd + j] + M7[i * nd + j];
            C12[i * nd + j] = M3[i * nd + j] + M5[i * nd + j];
            C21[i * nd + j] = M2[i * nd + j] + M4[i * nd + j];
            C22[i * nd + j] = M1[i * nd + j] - M2[i * nd + j] + M3[i * nd + j] + M6[i * nd + j];
        }

    delete[] M1;
    delete[] M2;
    delete[] M3;
    delete[] M4;
    delete[] M5;
    delete[] M6;
    delete[] M7;
    delete[] A11;
    delete[] A12;
    delete[] A21;
    delete[] A22;
    delete[] B11;
    delete[] B12;
    delete[] B21;
    delete[] B22;

    int *C = rassemblement(C11, C12, C21, C22, nd);
    
    delete[] C11;
    delete[] C12;
    delete[] C21;
    delete[] C22;


    chrono::time_point<chrono::system_clock> end = chrono::system_clock::now();
    chrono::duration<double> elapsed_seconds = end-start;
    cout << "strassen séquentiel : \t\t" << elapsed_seconds.count() << endl;

    return C;
}

int *produit_Strassen_rec(int *A, int *B, int seuil)
{

    if(seuil<=32) {
        return produit_sequentiel_sstps(A,B,seuil);
    }

    int nd = seuil / 2;
    int *A11, *A12, *A21, *A22, *B11, *B12, *B21, *B22;

    int *C11, *C12, *C21, *C22;

    int *M1, *M2, *M3, *M4, *M5, *M6, *M7;

    C11 = new int[nd * nd];
    C12 = new int[nd * nd];
    C21 = new int[nd * nd];
    C22 = new int[nd * nd];   



    #pragma omp parallel
    {

        #pragma omp task shared(A11, A12, A21, A22) 
        {
            extraction(A, &A11, &A12, &A21, &A22, seuil);
        }

        #pragma omp task shared(B11, B12, B21, B22) 
        {
            extraction(B, &B11, &B12, &B21, &B22, seuil);
        }

        #pragma omp taskwait

        #pragma omp task shared(M1, A11, A22, B11, B22) 
        {
            M1 = calcul1rec(A11, A22, B11, B22, nd);
        }
        #pragma omp task shared(M2, A21, A22, B11) 
        {
            M2 = calcul3rec(A21, A22, B11, nd);
        }
        #pragma omp task shared(M3, A11, B12, B22) 
        {
            M3 = calcul4rec(A11, B12, B22, nd);
        }
        #pragma omp task shared(M4, A22, B21, B11) 
        {
            M4 = calcul4rec(A22, B21, B11, nd);
        }
        #pragma omp task shared(M5, A11, A12, B22) 
        {
            M5 = calcul3rec(A11, A12, B22, nd);
        }
        #pragma omp task shared(M6, A21, A11, B11, B12) 
        {
            M6 = calcul2rec(A21, A11, B11, B12, nd);
        }
        #pragma omp task shared(M7, A12, A22, B21, B22) 
        {
            M7 = calcul2rec(A12, A22, B21, B22, nd);
        }

        #pragma omp taskwait

    }

    for (int i = 0; i < nd; i++) {
        for (int j = 0; j < nd; j++) {
            C11[i * nd + j] = M1[i * nd + j] + M4[i * nd + j] - M5[i * nd + j] + M7[i * nd + j];
            C12[i * nd + j] = M3[i * nd + j] + M5[i * nd + j];
            C21[i * nd + j] = M2[i * nd + j] + M4[i * nd + j];
            C22[i * nd + j] = M1[i * nd + j] - M2[i * nd + j] + M3[i * nd + j] + M6[i * nd + j];
        }
    }

    delete[] M1;
    delete[] M2;
    delete[] M3;
    delete[] M4;
    delete[] M5;
    delete[] M6;
    delete[] M7;

    int *C = rassemblement(C11, C12, C21, C22, nd);

    delete[] C11;
    delete[] C12;
    delete[] C21;
    delete[] C22;
    delete[] A11;
    delete[] A12;
    delete[] A21;
    delete[] A22;
    delete[] B11;
    delete[] B12;
    delete[] B21;
    delete[] B22;

    return C;
}

