#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#include <math.h>
#include <time.h>
#include "vectorP.h"


int apply_algorithm_red(int rank, float dx2, vectorP *localVec, vectorP *rhs) {
	int i;
	for(i=0; i < localVec->height_local - 1; i+=2)
	{
		if (i == 0 && rank == 0) {
			localVec->data[i] = -0.5*(dx2*rhs->data[i]-localVec->data[i+1]);
		}
		else if (i == 0) {
			localVec->data[i] = -0.5*(dx2*rhs->data[i]-localVec->data[i+1]-localVec->pad_data);
		}
		else {
			localVec->data[i] = -0.5*(dx2*rhs->data[i]-localVec->data[i-1]-localVec->data[i+1]);
		}
	}
	return 0;
} 

int apply_algorithm_black(int rank, int n_procs, float dx2, vectorP *localVec, vectorP *rhs) {
	int j;
	for(j=1; j < localVec->height_local; j+=2)
	{
		if (j == localVec->height_local - 1 && rank == n_procs - 1) {
			localVec->data[j] = -0.5*(dx2*rhs->data[j]-localVec->data[j-1]);
		}
		else if (j == localVec->height_local - 1) {
			localVec->data[j] = -0.5*(dx2*rhs->data[j]-localVec->data[j-1]-localVec->pad_data);
		}
		else {
			localVec->data[j] = -0.5*(dx2*rhs->data[j]-localVec->data[j-1]-localVec->data[j+1]);
		}
	}
}

int main(int argc, char** argv){
	clock_t beginning, ending;
	double total_t;

    beginning = clock();

	MPI_Init(&argc, &argv);
	if(argc > 3){
		printf("Should call as exectutable <number-of-entries-in-global-array> <dx> \n");
	}
	//printf("argc : %d \n", argc);
	int M = atoi(argv[1]);
	if(M % 2 != 0){
		printf("Number of entries needs to be an even number \n");
	}; 
	//printf("M : %d \n", M);

	float dx = atof(argv[2]);
 	//printf("dx: %f \n", dx);
	float dx2 = pow(dx, 2);
	
	int i, j, iter, rank_iter;
	int max_iters = 1000;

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

	flag = allocate_vectorP(&rhs, M, MPI_COMM_WORLD);
	flag = allocate_vectorP(&localVec, M, MPI_COMM_WORLD);
	localVec.pad_data = 0;

	flag = initialize_vectorP(&localVec); //currently setting all data to 0
	flag = initialize_vectorP(&rhs); //currently setting all data to 0

	// actually put the data into the vector
	inject_data_into_vectorP(temp_data, &localVec); 
	inject_data_into_vectorP(rhs_vec, &rhs); 

    	// print the data for each process in order
    	MPI_Status status;

	// full array (will have space allocated only on root)
	float *globalData;
	float *globalData_last;
	if(rank == 0){
		globalData = (float *)malloc(M*sizeof(float));
		globalData_last = (float *)malloc(M*sizeof(float));
		//printf("Rank %d has data[0] before gather = %d \n",rank, data[0]);
	}
 
	double sum_sub, norm2; 
	float diff, sq_diff;
	
	int done = 0;
		
	for (iter = 0; iter < max_iters; iter++) {
		if(rank == 0){
			for(i=0; i < M; i++){
				globalData_last[i] = globalData[i];
			}
		}
		
		apply_algorithm_red(rank, dx2, &localVec, &rhs);

		MPI_Gather(localVec.data, M_local, MPI_FLOAT, globalData, M_local, MPI_FLOAT, 0, MPI_COMM_WORLD);
		
		MPI_Scatter(globalData, M_local, MPI_FLOAT, localVec.data, M_local, MPI_FLOAT, 0, MPI_COMM_WORLD); //debugged this using mpitutortial.com/mpi-scatter-gather-and-allgather - realized we were only calling on rank 0
		
		if(rank == 0){
			// rank 0
			
			localVec.pad_data = globalData[M_local];
			
			// other ranks
			for (rank_iter = 1; rank_iter < n_procs - 1; rank_iter++) {
				int upperPadIndex = (M_local + 1) * rank_iter;
				MPI_Send(&globalData[upperPadIndex], 1, MPI_FLOAT, rank_iter, 2000, MPI_COMM_WORLD);
			}
		}
		else if (rank != n_procs - 1) {
			MPI_Recv(&localVec.pad_data, 1, MPI_FLOAT, 0, 2000, MPI_COMM_WORLD, &status);
		}
		
		apply_algorithm_black(rank, n_procs, dx2, &localVec, &rhs);
		
		MPI_Gather(localVec.data, M_local, MPI_FLOAT, globalData, M_local, MPI_FLOAT, 0, MPI_COMM_WORLD);
	
		MPI_Scatter(globalData, M_local, MPI_FLOAT, localVec.data, M_local, MPI_FLOAT, 0, MPI_COMM_WORLD); //debugged this using mpitutortial.com/mpi-scatter-gather-and-allgather - realized we were only calling o    n rank 0
		if(rank == 0){
				
			// rank 0
			localVec.pad_data = globalData[M_local];
			
			// other ranks
			for (rank_iter = 1; rank_iter < n_procs; rank_iter++) {
				int lowerPadIndex = M_local * rank_iter - 1;
				MPI_Send(&globalData[lowerPadIndex], 1, MPI_FLOAT, rank_iter, 2001, MPI_COMM_WORLD);
			}
		}
		else {
			MPI_Recv(&localVec.pad_data, 1, MPI_FLOAT, 0, 2001, MPI_COMM_WORLD, &status);
		}		


		if(rank == 0){
			// error calculations
			sum_sub = 0;
			norm2 = 0;
			for(i = 0; i < M; i++){
				diff = globalData[i] - globalData_last[i];
				sq_diff = pow(diff,2);;
				sum_sub += sq_diff;
			}
			norm2 = sqrt(sum_sub);
			if(fabs(norm2) < 5e-12){
				done = 1;
			}
		}
		
		MPI_Bcast(&done, 1, MPI_INT, 0, MPI_COMM_WORLD);
		if (done) break;
		
		
 	}


	if(rank == 0){
		printf("Gauss-Seidel Results \n");
		printf("---------------------------- \n");
		printf("Total iteration count: %d \n", iter);
		printf("Final Convergence Error: %e \n", norm2); // referenced class user website for %e call from wisc.edu
		printf("Global vec after full gauss-seidel:\n ");
    		for(j=0; j<M; ++j) printf("%f \t", globalData[j]);
		printf("\n");	
	}

	ending = clock();

    total_t = (double)(ending - beginning) / CLOCKS_PER_SEC;
	
	if (rank == 0) {
		printf("\nTotal time: %f\n", total_t);
	}
	
	// cleanup
 	free(temp_data);
 	flag = deallocate_vectorP(&localVec);
 	MPI_Finalize();
	return flag;
};
