#include "vector.h"

int build_lap_1D(vector *aVector, unsigned int dx,  unsigned int dy){
	int P = -2/(pow(dx,2);
	int E = 1/pow(dx,2);
	int W = E;
	
	unsigned int Nx = aVector->Nx;
	unsigned int Ny = aVector->Ny;

	//assuming periodic BC
	int i; 
	int j;
	for(i=0;i<Ny;i++){
		for(j=0;j<Nx;j++){
			int row = Nx*i + j;
			if(j=0=){
				aVector->data[row] = P;
				aVector->data[row + 1] = E;
				aVector->data[row - Nx] = W;	
			}
			if(j==(Nx-1)){
				aVector->data[row] = P;
				aVector->data[row - 1] = W; 
				aVector->data[row - Nx] = E;
			}
			else{
				aVector->data[row] = P;
				aVector->data[row+1] = E;
				aVector->data[row-1] = W;
			}
		}
	}
};
