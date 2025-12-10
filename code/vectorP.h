#ifndef _VECTORP_H
#define _VECTORP_H

#include <mpi.h>
#include <vector.h>

typedef struct vectorP_tag {
	float *data;
	int padding; 
	int height_local;
	int height_padded;
	int height_global;
	int r0;
	MPI_Comm comm;
} vectorP;

int allocate_Vector(vectorP* localVec, int M, int padding, MPI_Comm comm);

int initialize_Vector(vectorP* localVec);

int deallocate_Vector(vectorP* localVec);

int extract_unpadded_data_from_Vector(float* data, vector* aVector);
