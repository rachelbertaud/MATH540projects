#include "vector.h"
#include <math.h>
#include <stdio.h>
int build_lap_1D(vector *aVector, float dx){
	float P = -2/(dx*dx);
	float E = 1/(dx*dx);
	float W = E;
	
	unsigned int Nx = aVector->Nx;
	unsigned int Ny = aVector->Ny;

	//assuming dirichlet = 0 BC


		for(int j=0;j<Nx;j++){
			int row = Nx*j + j;
			if(j==0){
				int row_lp = Nx*j + (Nx - 1); // for right BC
				aVector->data[row] = P;

				aVector->data[row + 1] = E;

			}
			else if(j==(Nx-1)){
				int row_rp = row - (Nx -1); //for left BC

				aVector->data[row] = P;

				aVector->data[row - 1] = W; 

			}
			else{

				aVector->data[row] = P; //for middle (no BC)
                            
				aVector->data[row+1] = E;

				aVector->data[row-1] = W;

			}
		}

	return 0;
};

int build_lap_1D_P(float* Lap, float dx, int M){
	float P = -2/(dx*dx);
	float E = 1/(dx*dx);
	float W = E;
	
	int Nx = M;
	int Ny = M;

	//assuming dirichlet = 0 BC

		for(int j=0;j<Nx;j++){
			int row = Nx*j + j;
			if(j==0){
				int row_lp = Nx*j + (Nx - 1); // left BC
				Lap[row] = P;

				Lap[row + 1] = E;

			}
			else if(j==(Nx-1)){
				int row_rp = row - (Nx -1); //right BC

				Lap[row] = P;

				Lap[row - 1] = W; 

				counter += 1;
			}
			else{
				Lap[row] = P; //middle (no BC)
                           
				Lap[row+1] = E;

				Lap[row-1] = W;

			}
		}

	return 0;
};
