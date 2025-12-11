#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#include "vectorP.h"
#include "vector.h"

int main(int argc, char** argv){
	MPI_Init(&argc, &argv);
	if(argc < 1 || argc  > 1){
		printf("Should call as exectutable <number-of-entries-in-global-array> \n");
	}
	int M = atoi(argv[1]);
	if(M % 2 != 0){
		printf("Number of entries needs to be an even number \n");
	}; 
	
	int rank, n_procs;
	MPI_Comm_size(MPI_COMM_WORLD, &n_procs);
    	MPI_Comm_rank(MPI_COMM_WORLD, &rank);
	
	int M_local, r_start_local; // defines size of local unpadded array and index of local array in global array
	int flag = compute_subarray_size(M, n_procs, rank, &M_local, &r_start_local); 
	printf("Rank %d of %d processes gets %d entries of a global %d-entry array starting with the %d entry \n", rank, n_procs, M_local, M, r_start_local);

	// Initialize vector 
	vectorP localVec;
	if(rank = 1 || rank = (n_procs - 1)){
		 padding = 1;
	}
	else{
		padding = 2;
	}

	flag = allocate_vector(&localVec, M, padding, MPI_COMM_WORLD)
	flag = initialize_vector(&localVec); //currently setting all data to 1
	
	//float *temp_data = (float*)malloc(M_local*sizeof(float));
	//for(int j = 0; j<M_local; j++) tempdata[j] = (float)(1);
	
	
	vector RHS;
	
	if(rank = 0){
		vector globalVec;
		flag = init_vector(&globalVec, M, 1);
		for(int i=0; i<M; i++) globalVec[i] = 1; //initialize every entry of global vec to 1
	}
	MPI_Status status;
	 
	vectorP temp_data;
	
	

};
