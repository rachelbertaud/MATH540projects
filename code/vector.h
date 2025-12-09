#ifndef _VECTOR_H_
#define _VECTOR_H_

typedef struct vector_struct {
	unsigned int Nx; //number of columns in original matrix 
	unsigned int Ny; //number of rows in original matrix
	float *data; //where we will store vector data
} vector;

int init_vector(vector *aVector, unsigned int Nx, unsigned int Ny);
int print_vector(vector *aVector);

#endif
