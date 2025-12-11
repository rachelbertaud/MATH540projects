#ifndef _VECTORP_H
#define _VECTORP_H

#include <mpi.h>
#include <string.h>

typedef struct vectorP_tag {
	float *data; // the data local to this padded subset of the vector
	float pad_data_upper;
	float pad_data_lower;
	int padding_lower;
	int padding_upper;
	int height_local; // height of local vector (with no pads)
	int height_padded; //height of local padded vector
	int r0; // starting index of local unpadded data in the global array
	MPI_Comm comm; // communicator over which global vector is distributed
} vectorP;

// M = total number of entries in global verctor
// P = number of processors in communicator over which to distribute the vector
// k = rank of this process
// Mk will be overwritten with local number of entries
// r0 will be overwritten with start index of local subset
int compute_subarray_size(int M, int P, int k, int* Mk, int* r0);

// allocate the space for the vector
// localVec is the distributed piece of the vector on this process
// M is the overall number of entries in the global vector
// padding is how many padding ghost cells should go on the vector in total
// comm is the communicator over which the global vector is distributed
int allocate_vectorP(vectorP* localVec, int M, int padding_lower, int padding_upper, MPI_Comm comm);

int initialize_vectorP(vectorP* localVec);

int deallocate_vectorP(vectorP* localVec);

// data is the local subset of data to start writing into the local vector's unpadded 
// parts of localVec->data
void inject_data_into_vectorP(float* data, vectorP* localVec);

#endif