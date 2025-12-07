#include "vector.h"
#include <stdio.h>
#include <stdlib.h>

int initVector(vector *aVector, unsigned int Nx, unsigned int Ny){
	aVector->Nx = Nx;
	aVector->Ny = Ny; 
	
	//fill data of inital vector with zeros!
	aVector->data = (float *)calloc(Nx*Ny, sizeof(float)); //initializing memory of zeros for init vector!

	return 0;
};
