#ifndef __GAUSSSEIDELPUTILS_H__
#define __GAUSSSEIDELPUTILS_H__

int apply_algorithm_red(int rank, float dx2, vectorP *localVec, vectorP *rhs);
int apply_algorithm_black(int rank, int n_procs, float dx2, vectorP *localVec, vectorP *rhs);

#endif