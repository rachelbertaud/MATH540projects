#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#include <string.h>
#include "vectorP.h"

int allocate_vectorP(vectorP* localVec, int M, int padding, MPI_Comm comm){
	int rank, size; 
	MPI_Comm_size(comm, &size);
	MPI_Comm_rank(comm, &rank);
	int height_local, r0;

	localVec->padding = padding; // define padding aorund local vec (this will be hard-coded as 1 or 2 depending on indexing)
	localVec->height_local = height_local; // define local height
	localVec->height_padded = height_local + padding;
	localVec->height_global = M; //size of global array
	localVec->data = (float*)malloc((localVec->height_padded)*sizeof(float));
	int flag;
	if(localVec->data == NULL){
        fprintf(stderr, "Error allocating image data. \n");
		flag = 1;
		return 0;
	}

	return flag;
}

int initialize_vectorP(vectorP* localVec){
    int n_vals = localVec->height_padded;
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
		printf("Size of data not equally divisiably amoung processors \n");
		return 1;
	}
	*Mk = M/P;
	*r0 = (k-1)*(*Mk);
	return 0;
} 

int deallocate_vectorP(vectorP* localVec){
    localVec->padding = 0;
    localVec->height_local = 0;
    localVec->height_padded = 0;
    localVec->height_global = 0;
    localVec->r0 = -1;
    localVec->comm = MPI_COMM_NULL;
    free(localVec->data);
    localVec->data = NULL;
    return 0;
}

// data is the padded data to start writing into the local vector's data array
void inject_data_into_vectorP(float* data, vectorP* localVec){
    int j;
    for(j=0; j<localVec->height_padded; ++j){
		localVec->data[j] = data[j];
    }
}

// Fill in array pointed to by data with height_local entries of the 
// unpadded subarray of localVec
void extract_unpadded_data_from_vectorP(float* data, vectorP* localVec){
	int i;
	int h = localVec->height_local;
	int p = localVec->padding;
	for (i=0; i<h; i+=2) {
		data[i] = localVec->data[i+(p-1)];
	}
}
