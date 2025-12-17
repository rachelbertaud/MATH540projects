#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#include <math.h>
#include <time.h>
#include "vectorP.h"
#include "laplacian.h"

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

int matrix_multiply_P(float* A, float* x, float* b, int M) {
    int i, j;
    int Nx = M;
    int Ny = M;
    for (i = 0; i < Ny; i++) {
	b[i] = 0;
        for (j=0; j < Nx; j++) {
            // compute index in matrix
            int index = i * Ny + j;
	    //printf("index : %d \n", index);
	    //printf("A[index} = %f \n", A[index]);
            //printf("j: %d \n", j);
	    //printf("x[j] : %f \n", x[j]);
            b[i] += A[index] * x[j];
        }
    }

    return 0;
}

// code to make error file

int make_open_error_file(FILE *filePtr){
	filePtr = fopen("results/error.txt", "w"); // refernced from project one
	if(filePtr == NULL){
    		printf("ERROR in opening file in writeToFile \n");
    		return 1;
    	}
	fprintf(filePtr, "Error at each iteration \n");
}

int allocate_error_checker(float* Lap, float* rhs_check, float dx, int M){

	rhs_check = (float *)calloc(M,sizeof(float));
	Lap = (float *)calloc((M*M),sizeof(float));
 
	flag = build_lap_1D_P(Lap, dx, M);
}

int check_error(float* rhs_check, float* globalRHS, float* Lap, float* globalData, int M, FILE* filePtr){
	flag = matrix_multiply_P(Lap, globalData, rhs_check, M);
	
	double sum_sub = 0;
	double norm2 = 0;
	double sum = 0;
	for(i = 0; i < M; i++){
		diff = rhs_check[i] - globalRHS[i];
		sq_diff = diff*diff;
		sum_sub += sq_diff;
		sum += globalRHS[i]*globalRHS[i];
	}
	norm2 = sqrt(sum_sub)/sqrt(sum);
	fprintf(filePtr, "%f \n", norm2);
	
	return norm2; 
}

int convergence_checker(float* globalData, float* globalData_last, int check_c){
	// confirming convergence and forcing to break once converged
	double sum_sub = 0;
	double norm2 = 0;
	double sq_diff = 0;
	double diff = 0;
	for(i = 0; i < M; i++){
		diff = globalData[i] - globalData_last[i];
		sq_diff = diff*diff;
		sum_sub += sq_diff;
	}
	norm2 = sqrt(sum_sub);
	if(fabs(norm2) < 5e-5){
		check_c = 1;
	}
	
	return check_c;
}
