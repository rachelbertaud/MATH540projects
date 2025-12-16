#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#include <math.h>
#include <time.h>
#include "vectorP.h"
#include "gaussSeidelPUtils.h"
#include "vector.h"
#include "laplacian.h"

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
 	printf("dx: %f \n", dx);
	float dx2 = pow(dx, 2);
	
	int i, j, iter, rank_iter;
	int max_iters = 1000;
	
	int flag;
	int rank, n_procs;
	MPI_Comm_size(MPI_COMM_WORLD, &n_procs);
 	MPI_Comm_rank(MPI_COMM_WORLD, &rank);
	
	   
	// Initialize guess vector and RHS vector
	vectorP localVec;
	vectorP rhs;

	flag = allocate_vectorP(&rhs, M, MPI_COMM_WORLD);
	flag = allocate_vectorP(&localVec, M, MPI_COMM_WORLD);
	localVec.pad_data = 0;

	flag = initialize_vectorP(&localVec); //currently setting all data to 0
	flag = initialize_vectorP(&rhs); //currently setting all data to 0
	
	int M_local = localVec.height_local;
	// actually put the data into the vector
	// for rhs and global RHS - make sure these are the same.
	int k;
	for (k = 0; k < M_local; k++) {
		rhs.data[k] = 1.0;
	}
	
	if(rank == 0){
		float* globalRHS;
		globalRHS = (float *)malloc(M*sizeof(float));
		for(int r = 0; r < M; r++){
			globalRHS[r] = 1.0;
		}
	}

	//no init for localVec, we want it to start at 0. but if you wanted to change that, can be done here. 
	//
	
    	// print the data for each process in order
    	MPI_Status status;

	// full array (will have space allocated only on root)
	float *globalData;
	float *globalData_last;
	if(rank == 0){
		globalData = (float *)calloc(M,sizeof(float));
		globalData_last = (float *)calloc(M,sizeof(float));
		//printf("Rank %d has data[0] before gather = %d \n",rank, data[0]);
	}
 
	double sum,sum_sub, norm2; 
	float diff, sq_diff;
	
	
	int done = 0;
	int check_c = 0;
		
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
			// confirming convergence
			sum_sub = 0;
			norm2 = 0;
			for(i = 0; i < M; i++){
				diff = globalData[i] - globalData_last[i];
				sq_diff = pow(diff,2);;
				sum_sub += sq_diff;
			}
			norm2 = sqrt(sum_sub);
			if(fabs(norm2) < 5e-12){
				check_c = 1;
			}
		}
					
		
		MPI_Bcast(&check_c, 1, MPI_INT, 0, MPI_COMM_WORLD);
		if (check_c) break;
		
		
 	}
	
	float* Lap;
        float* rhs_check;
	MPI_Barrier(MPI_COMM_WORLD);
	if(rank == 0){
		int flag;
		//float* Lap;
		//float* rhs_check;
	
		rhs_check = (float *)calloc(M,sizeof(float));
		Lap = (float *)calloc((M*M),sizeof(float));
		for(int i = 0; i < (M*M); i++){
               	if(i % M == 0) printf("\n");
                	printf("%f \t", Lap[i]);
             	}
		printf("\n"); 
		flag = build_lap_1D_P(Lap, dx, M);
		for(int i = 0; i < (M*M); i++){
           		if(i % M == 0) printf("\n");
                	printf("%f \t", Lap[i]);
 		}               
		printf("\n");
		for(int i = 0; i < (M); i++){
                    printf("%f \n", rhs_check[i]);
                }
	
		flag = matrix_multiply_P(Lap, globalData, rhs_check, M);
	
		for(int i = 0; i < (M); i++){ 
                      	printf("%f \n", rhs_check[i]);
                }

		sum_sub = 0;
		norm2 = 0;
		for(i = 0; i < M; i++){
			diff = rhs_check[i] - rhs.data[i];
			sq_diff = pow(diff,2);;
			sum_sub += sq_diff;
			sum += pow(rhs.data[i], 2);
		}
		norm2 = sqrt(sum_sub)/sqrt(sum);
	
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
 	flag = deallocate_vectorP(&localVec);
 	flag = deallocate_vectorP(&rhs);
	if(rank == 0){
		free(globalData);
 		free(globalData_last);
		//free(temp_data);
 		//flag = deallocate_vectorP(&localVec);
 	}
 	MPI_Finalize();
	return flag;
};
