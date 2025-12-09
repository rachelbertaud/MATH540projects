#include "vector.h"
#include <math.h>

int build_lap_1D(vector *aVector, double dx,  double dy){
	double P = -2.0/(pow(dx,2));
	double E = 1.0/(pow(dx,2));
	double W = E;
	
	unsigned int Nx = aVector->Nx;
	unsigned int Ny = aVector->Ny;

	//assuming periodic BC
	int i; 
	int j;
	for(i=0;i<Ny;i++){
		for(j=0;j<Nx;j++){
			int row = Nx*i + j;
			if(j==0){
				int row_lp = Nx*i + (Nx - 1);
				aVector->data[row] = P;
				aVector->data[row + 1] = E;
				aVector->data[row_lp] = W;	
			}
			else if(j==(Nx-1)){
				int row_rp = Nx*i;
				aVector->data[row] = P;
				aVector->data[row - 1] = W; 
				aVector->data[row_rp] = E;
			}
			else{
				aVector->data[row] = P;
				aVector->data[row+1] = E;
				aVector->data[row-1] = W;
			}
		}
	}
	return 0;
};
