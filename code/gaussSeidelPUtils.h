#ifndef __GAUSSSEIDELPUTILS_H__
#define __GAUSSSEIDELPUTILS_H__

int apply_algorithm_red(int rank, float dx2, vectorP *localVec, vectorP *rhs);
int apply_algorithm_black(int rank, int n_procs, float dx2, vectorP *localVec, vectorP *rhs);

int matrix_multiply_P(float* A, float* x, float* b, int M);

int make_open_error_file(FILE *filePtr);
int allocate_error_checker(float* Lap, float* rhs_check, float dx, int M);
int check_error(float* rhs_check, float* globalRHS, float* Lap, float* globalData, int M, FILE* filePtr);
int convergence_checker(float* globalData, float* globalData_last, int check_c);
#endif
