#include "vector.h"
#include <math.h>
#include <stdio.h>
int build_lap_1D(vector *aVector, float dx){
	float P = -2/(dx*dx);
	float E = 1/(dx*dx);
	float W = E;
	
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
				printf("P, j=0, i=%f \n", i);
				print_vector(aVector);
				aVector->data[row + 1] = E;
				printf("E, j=0, i=%f \n", i);
				print_vector(aVector);
				aVector->data[row_lp] = W;
				printf("W,j=0, i=%f \n", i);	
				print_vector(aVector);
			}
			else if(j==(Nx-1)){
				int row_rp = Nx*i;
				printf("In Nx - 1 loop. j = %d \n", j); 
				aVector->data[row] = P;
				aVector->data[row - 1] = W; 
				aVector->data[row_rp] = E;
			}
			else{
				printf("Inside else condition, j - %d \n",j);	
				aVector->data[row] = P;
				aVector->data[row+1] = E;
				aVector->data[row-1] = W;
			}
		}
	}
	return 0;
};
