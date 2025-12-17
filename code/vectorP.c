#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#include <string.h>
#include "vectorP.h"

// This file uses code from Lab 04. 


int allocate_vectorP(vectorP* localVec, int M, MPI_Comm comm){
	int rank, size; 
	MPI_Comm_size(comm, &size);
	MPI_Comm_rank(comm, &rank);
	int height_local, r0;
    int flag = 0;
    flag = compute_subarray_size(M, size, rank, &height_local, &r0);

	localVec->height_local = height_local;
	localVec->data = (float*)malloc((localVec->height_local)*sizeof(float));
	
	if(localVec->data == NULL){
        fprintf(stderr, "Error allocating image data. \n");
		flag = 1;
		return 0;
	}

	return flag;
}

int initialize_vectorP(vectorP* localVec){
    int n_vals = localVec->height_local;
    memset(localVec->data, 0, n_vals*sizeof(float));
    return 0;
}

// M = total number of entries in global vector
// P = number of processors in communicator over which to distribute the vector
// k = rank of this process
// Mk will be overwritten with local number of entries
// r0 will be overwritten with start index of local subset
int compute_subarray_size(int M, int P, int k, int* Mk, int* r0){
	if(M % P != 0){
		printf("Size of data not equally divisible among processors \n");
		return 1;
	}
	*Mk = M/P;
	*r0 = k*(*Mk);
	return 0;
} 

int deallocate_vectorP(vectorP* localVec){
    localVec->height_local = 0;
    localVec->r0 = -1;
    localVec->comm = MPI_COMM_NULL;
    free(localVec->data);
    localVec->data = NULL;
    return 0;
}

// data is the padded data to start writing into the local vector's data array
void inject_data_into_vectorP(float* data, vectorP* localVec){
    int j;
    for(j=0; j<localVec->height_local; ++j){
		localVec->data[j] = data[j];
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
