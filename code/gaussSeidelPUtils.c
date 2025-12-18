#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#include <math.h>
#include <time.h>
#include "vectorP.h"
#include "vector.h"
#include "laplacian.h"

// updates red entries ("odd" indices) of localVec using the Gauss-Seidel algorithm
int apply_algorithm_red(int rank, float dx2, vectorP *localVec, vectorP *rhs) {
	int i;
	for(i=0; i < localVec->height_local - 1; i+=2)
	{
		if (i == 0 && rank == 0) {
			localVec->data[i] = -0.5*(dx2*rhs->data[i]-localVec->data[i+1]);
		}
		else if (i == 0) {
			localVec->data[i] = -0.5*(dx2*rhs->data[i]-localVec->data[i+1]-localVec->pad_data);
		}
		else {
			localVec->data[i] = -0.5*(dx2*rhs->data[i]-localVec->data[i-1]-localVec->data[i+1]);
		}
	}
	return 0;
} 

// updates black entries ("even" indices) of localVec using the Gauss-Seidel algorithm
int apply_algorithm_black(int rank, int n_procs, float dx2, vectorP *localVec, vectorP *rhs) {
	int j;
	for(j=1; j < localVec->height_local; j+=2)
	{
		if (j == localVec->height_local - 1 && rank == n_procs - 1) {
			localVec->data[j] = -0.5*(dx2*rhs->data[j]-localVec->data[j-1]);
		}
		else if (j == localVec->height_local - 1) {
			localVec->data[j] = -0.5*(dx2*rhs->data[j]-localVec->data[j-1]-localVec->pad_data);
		}
		else {
			localVec->data[j] = -0.5*(dx2*rhs->data[j]-localVec->data[j-1]-localVec->data[j+1]);
		}
	}
}

// computes Ax and stores the result in b
int matrix_multiply_P(float* A, float* x, float* b, int M) {
    int i, j;
    int Nx = M;
    int Ny = M;
    for (i = 0; i < Ny; i++) {
	b[i] = 0;
        for (j=0; j < Nx; j++) {
            // compute index in matrix
            int index = i * Ny + j;
            b[i] += A[index] * x[j];
        }
    }

    return 0;
}

// computes the norm 2 error between globalRHS and rhs_check
double check_error(float* rhs_check, float* globalRHS, int M){
	double sum_sub = 0;
	double norm2 = 0;
	double sum = 0;
	double sq_diff; 
	double diff = 0;
	for(int i = 0; i < M; i++){
		diff = rhs_check[i] - globalRHS[i]; // calculate difference between x aprrox and x actual
		sq_diff = diff*diff; // square difference
		sum_sub += sq_diff; // add all squared differences for each index together
		sum += globalRHS[i]*globalRHS[i]; // add squares of x actual
	}
	norm2 = sqrt(sum_sub)/sqrt(sum); //compute norm 2 error
	
	return norm2; 
}

// determines whether or not the guess has converged, to a tolerance of 5e-7
int convergence_checker(float* globalData, float* globalData_last, int check_c, int M){
	// confirming convergence and forcing to break once converged
	double sum_sub = 0;
	double norm2 = 0;
	double sq_diff = 0;
	double diff = 0;
	for(int i = 0; i < M; i++){
		diff = globalData[i] - globalData_last[i]; // calculate difference between last iteration x and this iteration x
		sq_diff = diff*diff;	//square that difference
		sum_sub += sq_diff; //sum all the differences for each index
	}
	norm2 = sqrt(sum_sub); //calculate norm2 difference
	if(fabs(norm2 - 0.0) < 5e-7){ //if norm2 difference close to zero
		check_c = 1; //set break indicator to 1
	}
	
	return check_c; // return break indicator
}
