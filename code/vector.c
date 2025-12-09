#include "vector.h"
#include <stdio.h>
#include <stdlib.h>

int init_vector(vector *aVector, unsigned int Nx, unsigned int Ny){
	aVector->Nx = Nx;
	aVector->Ny = Ny; 
	
	//fill data of inital vector with zeros!
	aVector->data = (float *)calloc(Nx*Ny, sizeof(float)); //initializing memory of zeros for init vector!

	return 0;
};

int print_vector(vector *aVector) {
	int i, j; 

	for (i = 0; i < aVector->Ny; i++) {
        //aVector->data[i] = 0;
        for (j=0; j < aVector->Nx; j++) {
            // compute index in matrix
            int index = i * aVector->Ny + j;
			if (aVector->data[index] < 0) {
        		printf("%.2f ", aVector->data[index]);
			}
			else {
				printf("%.2f  ", aVector->data[index]);
			}
        }
		printf("\n");
    }
}
