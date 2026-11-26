#ifndef PRODUITMATRICES_HPP
#define PRODUITMATRICES_HPP

#include <iostream>
#include <assert.h>

#include <omp.h>
#include <random>
#include <chrono>
#include <ctime>


void afficher(int* M, int n);
int* extraction11(int* M, int n);
int* extraction12(int* M, int n);
int* extraction21(int* M, int n);
int* extraction22(int* M, int n);
void extraction(int* M, int **M11, int** M12, int** M21, int **M22, int n);
int* rassemblement(int* M11, int* M12, int* M21, int* M22, int n);
bool compare(int* M1, int* M2, int n);
int* produit_sequentiel(int* A, int* B, int size);
int* produit_sequentiel_sstps(int* A, int* B, int size);


int* somme(int* A, int* B, int n);
int* difference(int* A, int* B, int n);
int* calcul1(int* T1, int* T2, int* T3, int* T4, int n);
int* calcul2(int* T1, int* T2, int* T3, int* T4, int n);
int* calcul3(int* T1, int* T2, int* T3, int n);
int* calcul4(int* T1, int* T2, int* T3, int n);

int* produit_Strassen_seq(int* A, int* B, int n);

int* calcul1rec(int* T1, int* T2, int* T3, int* T4, int n);
int* calcul2rec(int* T1, int* T2, int* T3, int* T4, int n);
int* calcul3rec(int* T1, int* T2, int* T3, int n);
int* calcul4rec(int* T1, int* T2, int* T3, int n);
int* produit_Strassen_rec(int* A, int* B, int seuil);


#endif