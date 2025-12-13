#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#include <math.h>
#include "vectorP.h"

int update_red(vectorP *rhs, vectorP *target_vec, float dx) {
	int i;

    float dx2 = pow(dx, 2);
    
    // red
    for(i=0; i < target_vec->height_local - 1; i+=2)
    {
        if (i == 0) {
            target_vec->data[i] = -0.5*(dx2*rhs->data[i]-target_vec->data[i+1]);
       	}
        else {
            target_vec->data[i] = -0.5*(dx2*rhs->data[i]-target_vec->data[i-1]-target_vec->data[i+1]);
        }
    }
}

int main(int argc, char** argv){
	MPI_Init(&argc, &argv);
	if(argc  > 1){
		printf("Should call as exectutable <number-of-entries-in-global-array> \n");
	}
	int M = atoi(argv[1]);
	if(M % 2 != 0){
		printf("Number of entries needs to be an even number \n");
	}; 
	printf("M : %d \n", M);
	// just initialize dx here for now
	float dx = 1.0;
	
	int rank_iter;
	int rank, n_procs;
	MPI_Comm_size(MPI_COMM_WORLD, &n_procs);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
	
	int M_local, r_start_local; // defines size of local unpadded array and index of local array in global array
	int flag = compute_subarray_size(M, n_procs, rank, &M_local, &r_start_local); 
	printf("Rank %d of %d processes gets %d entries of a global %d-entry array starting with the %d entry \n", rank, n_procs, M_local, M, r_start_local);

	// fill temp vector with initial values, will be distributed across processes
	float *temp_data = (float*)malloc(M_local*sizeof(float));
	memset(temp_data, 0, M_local*sizeof(float));

	// fill rhs vector
	float *rhs_vec = (float*)malloc(M_local*sizeof(float));
	int k;
	for (k = 0; k < M_local; k++) {
		rhs_vec[k] = 1.0;
	}
   
	// Initialize guess vector and RHS vector
	vectorP localVec;
	vectorP rhs;

	flag = allocate_vectorP(&rhs, M, 0, 0, MPI_COMM_WORLD);

	if (rank == 0) {
		flag = allocate_vectorP(&localVec, M, 0, 1, MPI_COMM_WORLD);
		localVec.pad_data_upper = 0;
	}
	else if (rank == n_procs - 1) {
		flag = allocate_vectorP(&localVec, M, 1, 0, MPI_COMM_WORLD);
		localVec.pad_data_lower = 0;
	}
	else {
		flag = allocate_vectorP(&localVec, M, 1, 1, MPI_COMM_WORLD);
		localVec.pad_data_lower = 0;
		localVec.pad_data_upper = 0;
	}

	flag = initialize_vectorP(&localVec); //currently setting all data to 0
	flag = initialize_vectorP(&rhs); //currently setting all data to 0

	// actually put the data into the vector
	inject_data_into_vectorP(temp_data, &localVec); 
	inject_data_into_vectorP(rhs_vec, &rhs); 

    // print the data for each process in order
    MPI_Status status;
    int canPrint, j;
    if(rank > 0){
        MPI_Recv(&canPrint, 1, MPI_INT, rank-1, 0, MPI_COMM_WORLD, &status);
    }
    printf("Rank %d localVec originally has: \n", rank);
    for(j=0; j<M_local; ++j) printf("%f \t", localVec.data[j]);
    printf("\n");
	printf("Rank %d rhs originally has: \n", rank);
    for(j=0; j<M_local; ++j) printf("%f \t", rhs.data[j]);
    printf("\n");
    canPrint = 1;
    if(rank < n_procs-1) MPI_Send(&canPrint, 1, MPI_INT, rank+1, 0, MPI_COMM_WORLD);

	// red update
	int i, iter;
	int max_iters = 100;

    float dx2 = pow(dx, 2);

	// full array (will have space allocated only on root)
	float *globalData;
	if(rank == 0){
		globalData = (float *)malloc(M*sizeof(float));
		//printf("Rank %d has data[0] before gather = %d \n",rank, data[0]);
	}
    
	for (iter = 0; iter < max_iters; iter++) {
		// red
		for(i=0; i < localVec.height_local - 1; i+=2)
		{
			if (i == 0 && rank == 0) {
				localVec.data[i] = -0.5*(dx2*rhs.data[i]-localVec.data[i+1]);
			}
			else if (i == 0) {
				localVec.data[i] = -0.5*(dx2*rhs.data[i]-localVec.data[i+1]-localVec.pad_data_lower);
			}
			else {
				localVec.data[i] = -0.5*(dx2*rhs.data[i]-localVec.data[i-1]-localVec.data[i+1]);
			}
		}

		printf("Rank %d after one iteration of red has: \n", rank);
		for(j=0; j<M_local; ++j) printf("%f \t", localVec.data[j]);
		printf("\n");
		canPrint = 1;
		if(rank < n_procs-1) MPI_Send(&canPrint, 1, MPI_INT, rank+1, 0, MPI_COMM_WORLD);

		MPI_Gather(localVec.data, M_local, MPI_FLOAT, globalData, M_local, MPI_FLOAT, 0, MPI_COMM_WORLD);

		// printf("Global vec after one iteration of red has: \n");
		// if(rank == 0){
		// 	for(j=0; j<M; ++j) printf("%f \t", globalData[j]);	
		// }
		if(rank == 0){
			// scatter interior data
			MPI_Scatter(globalData, M_local, MPI_FLOAT, localVec.data, M_local, MPI_FLOAT, 0, MPI_COMM_WORLD);
			
			// rank 0
			localVec.pad_data_upper = globalData[M_local];
			
			// ranks with both lower and upper padding
			for (rank_iter = 1; rank_iter < n_procs - 1; rank_iter++) {
				int lowerPadIndex = M_local * rank_iter - 2;
				int upperPadIndex = 2 * M_local * rank_iter;
				MPI_Send(&globalData[lowerPadIndex], 1, MPI_FLOAT, rank_iter, 1, MPI_COMM_WORLD);
				MPI_Send(&globalData[upperPadIndex], 1, MPI_FLOAT, rank_iter, 2, MPI_COMM_WORLD);
			}

			// final rank
			MPI_Send(&globalData[M_local * (n_procs - 1) - 2], 1, MPI_FLOAT, (n_procs - 1), 1, MPI_COMM_WORLD);
		}
		else {
			if (rank != n_procs - 1) {
				MPI_Recv(&localVec.pad_data_lower, 1, MPI_FLOAT, 0, 1, MPI_COMM_WORLD, &status);
				MPI_Recv(&localVec.pad_data_upper, 1, MPI_FLOAT, 0, 2, MPI_COMM_WORLD, &status);
			}
			else {
				MPI_Recv(&localVec.pad_data_lower, 1, MPI_FLOAT, 0, 1, MPI_COMM_WORLD, &status);
			}
		}

		// printf("Rank %d after distribution has: \n", rank);
		// for(j=0; j<M_local; ++j) printf("%f \t", localVec.data[j]);
		// printf("\n");
		// canPrint = 1;
		// if(rank < n_procs-1) MPI_Send(&canPrint, 1, MPI_INT, rank+1, 0, MPI_COMM_WORLD);

		// black 
		for(j=1; j < localVec.height_local; j+=2)
		{
			if (j == localVec.height_local - 1 && rank == n_procs - 1) {
				localVec.data[j] = -0.5*(dx2*rhs.data[j]-localVec.data[j-1]);
			}
			else if (j == localVec.height_local - 1) {
				localVec.data[j] = -0.5*(dx2*rhs.data[j]-localVec.data[j-1]-localVec.pad_data_upper);
			}
			else {
				localVec.data[j] = -0.5*(dx2*rhs.data[j]-localVec.data[j-1]-localVec.data[j+1]);
			}
		}

		MPI_Gather(localVec.data, M_local, MPI_FLOAT, globalData, M_local, MPI_FLOAT, 0, MPI_COMM_WORLD);

		// printf("Rank %d after one iteration of black has: \n", rank);
		// for(j=0; j<M_local; ++j) printf("%f \t", localVec.data[j]);
		// printf("\n");
		// canPrint = 1;
		// if(rank < n_procs-1) MPI_Send(&canPrint, 1, MPI_INT, rank+1, 0, MPI_COMM_WORLD);

		if(rank == 0){
			// scatter interior data
			MPI_Scatter(globalData, M_local, MPI_FLOAT, localVec.data, M_local, MPI_FLOAT, 0, MPI_COMM_WORLD);
			
			// rank 0
			localVec.pad_data_upper = globalData[M_local];
			
			// ranks with both lower and upper padding
			for (rank_iter = 1; rank_iter < n_procs - 1; rank_iter++) {
				int lowerPadIndex = M_local * rank_iter - 2;
				int upperPadIndex = 2 * M_local * rank_iter;
				MPI_Send(&globalData[lowerPadIndex], 1, MPI_FLOAT, rank_iter, 1, MPI_COMM_WORLD);
				MPI_Send(&globalData[upperPadIndex], 1, MPI_FLOAT, rank_iter, 2, MPI_COMM_WORLD);
			}

			// final rank
			MPI_Send(&globalData[M_local * (n_procs - 1) - 2], 1, MPI_FLOAT, (n_procs - 1), 1, MPI_COMM_WORLD);
		}
		else {
			if (rank != n_procs - 1) {
				MPI_Recv(&localVec.pad_data_lower, 1, MPI_FLOAT, 0, 1, MPI_COMM_WORLD, &status);
				MPI_Recv(&localVec.pad_data_upper, 1, MPI_FLOAT, 0, 2, MPI_COMM_WORLD, &status);
			}
			else {
				MPI_Recv(&localVec.pad_data_lower, 1, MPI_FLOAT, 0, 1, MPI_COMM_WORLD, &status);
			}
		}
	}

	printf("Global vec after full gauss-seidel: \n");
	if(rank == 0){
    	for(j=0; j<M; ++j) printf("%f \t", globalData[j]);	
	}

	// vector RHS;
	
	// if(rank = 0){
	// 	vector globalVec;
	// 	flag = init_vector(&globalVec, M, 1);
	// 	for(int i=0; i<M; i++) globalVec[i] = 1; //initialize every entry of global vec to 1
	// }
	// MPI_Status status;
	 
	// vectorP temp_data;
	
	// cleanup
    free(temp_data);
    flag = deallocate_vectorP(&localVec);
    MPI_Finalize();

};
