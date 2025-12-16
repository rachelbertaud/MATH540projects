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
	int counter = 0;
	//for(int i=0;i<Ny;i++){
		//int k = 0;
		for(int j=0;j<Nx;j++){
			int row = Nx*j + j;
			if(j==0){
				int row_lp = Nx*j + (Nx - 1);
				aVector->data[row] = P;
				//printf("P, j=%d, i=%d \n",j, i);
				//print_vector(aVector);
				aVector->data[row + 1] = E;
				//printf("E, j=%d, i=%d \n",j, i);
				//print_vector(aVector);
				//aVector->data[row_lp] = W;
				//printf("W,j=%d, i=%d \n",j, i);	
				//print_vector(aVector);
	//			k += 1;
				counter += 1;
			}
			else if(j==(Nx-1)){
				int row_rp = row - (Nx -1);
				//printf("In Nx - 1 condition. j = %d \n", j); 
				aVector->data[row] = P;
				//printf("P, j=%d, i=%d \n",j, i);
				//print_vector(aVector);
				aVector->data[row - 1] = W; 
				//printf("W, j=%d, i=%d \n",j, i);
                                //print_vector(aVector);
				//aVector->data[row_rp] = E;
				//printf("E, j=%d, i=%d \n",j, i);
                                //print_vector(aVector);
	//			k += 1;
				counter += 1;
			}
			else{
				//printf("Inside else condition, j =  %d \n",j);	
				//printf("Current row value: %d \n", row);
				aVector->data[row] = P;
				//printf("P, j=%d, i=%d \n",j, i);
                                //print_vector(aVector);                              
				aVector->data[row+1] = E;
				//printf("E, j=%d, i=%d \n",j, i);
                                //print_vector(aVector);
				aVector->data[row-1] = W;
				//printf("W, j=%d, i=%d \n",j, i);
                                //print_vector(aVector);
	//			k += 1;
				counter += 1;
			}
		}
	//}
	//printf("Counter Final Value: %d \n", counter);
	return 0;
};

int build_lap_1D_P(float* Lap, float dx, int M){
	float P = -2/(dx*dx);
	float E = 1/(dx*dx);
	float W = E;
	
	int Nx = M;
	int Ny = M;

	//assuming periodic BC
	int counter = 0;
	//for(int i=0;i<Ny;i++){
		//int k = 0;
		for(int j=0;j<Nx;j++){
			int row = Nx*j + j;
			if(j==0){
				int row_lp = Nx*j + (Nx - 1);
				Lap[row] = P;
				//printf("P, j=%d, i=%d \n",j, i);
				//print_vector(aVector);
				Lap[row + 1] = E;
				//printf("E, j=%d, i=%d \n",j, i);
				//print_vector(aVector);
				//Lap[row_lp] = W;
				//printf("W,j=%d, i=%d \n",j, i);	
				//print_vector(aVector);
	//			k += 1;
				counter += 1;
			}
			else if(j==(Nx-1)){
				int row_rp = row - (Nx -1);
				//printf("In Nx - 1 condition. j = %d \n", j); 
				Lap[row] = P;
				//printf("P, j=%d, i=%d \n",j, i);
				//print_vector(aVector);
				Lap[row - 1] = W; 
				//printf("W, j=%d, i=%d \n",j, i);
                                //print_vector(aVector);
				//Lap[row_rp] = E;
				//printf("E, j=%d, i=%d \n",j, i);
                                //print_vector(aVector);
	//			k += 1;
				counter += 1;
			}
			else{
				//printf("Inside else condition, j =  %d \n",j);	
				//printf("Current row value: %d \n", row);
				Lap[row] = P;
				//printf("P, j=%d, i=%d \n",j, i);
                                //print_vector(aVector);                              
				Lap[row+1] = E;
				//printf("E, j=%d, i=%d \n",j, i);
                                //print_vector(aVector);
				Lap[row-1] = W;
				//printf("W, j=%d, i=%d \n",j, i);
                                //print_vector(aVector);
	//			k += 1;
				counter += 1;
			}
		}
	//}
	//printf("Counter Final Value: %d \n", counter);
	return 0;
};
