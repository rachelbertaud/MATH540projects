#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#include "vectorP.h"

int main(int argc, char** argv){
	MPI_Init(&argc, &argv);
	if(argc < 1 || argc  > 1){
		printf("Should call as exectutable <number-of-entries-in-global-array> \n");
	}
	int M = atoi(argv[1]);
	if(M % 2 != 0){
		printf("Number of entries needs to be an even number \n");
	}; 
	
	int rank, nprocs;
	MPI_Comm_size(MPI_COMM_WORLD, &n_procs);
    	MPI_Comm_rank(MPI_COMM_WORLD, &rank);
	
	int M_local, r_start_local; // defines size of local unpadded array and index of local array in global array
	int flag = compute_subarray_size(M, n_procs, rank, &M_local, &r_start_local); 
	printf("Rank %d of %d processes gets %d entries of a global %d-entry array starting with the %d entry \n", rank, n_procs, M_local, M, r_start_local);

	// Initialize vector 
	vectorP aVec;
	flag = allocate_vector(&aVec, M, padding, MPI_COMM_WORLD)
};
