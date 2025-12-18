#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#include <math.h>
#include <time.h>
#include "../code/vectorP.h"
#include "../code/gaussSeidelPUtils.h"
#include "../code/vector.h"
#include "../code/laplacian.h"

int main(int argc, char** argv){

	//make and open file for human-friend changing in iterations
	FILE *filePtr;
	filePtr = fopen("results/change_over_iterations.txt", "w"); // refernced from project one
	if(filePtr == NULL){
    		printf("ERROR in opening file in writeToFile \n");
    		return 1;
    	}

	//make and open file for matlab friendly change in iterations
	FILE *filePtr1;
	filePtr1 = fopen("results/COIMatrix.txt","w");
	if(filePtr1 == NULL){
		printf("ERROR in opening file in writeToFile \n");
		return 1;
	}

	MPI_Init(&argc, &argv);
	if(argc > 3 || argc == 0 || argc == 1){
		printf("Should call as exectutable <number-of-entries-in-global-array> <dx> \n");
	}
	
	int M = atoi(argv[1]);
	if(M % 2 != 0){
		printf("Number of entries needs to be an even number \n");
	}; 
	

	float dx = atof(argv[2]);
	float dx2 = pow(dx, 2);
	
	int i, j, iter, rank_iter;
	int max_iters = 5;
	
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
	float* globalRHS;
	if(rank == 0){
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

	if(rank == 0){
		globalData = (float *)calloc(M,sizeof(float));
		
	}


	for (iter = 0; iter < max_iters; iter++) {
		MPI_Barrier(MPI_COMM_WORLD); //want to block so we are getting the exact data
		if(rank == 0){
			fprintf(filePtr, "globalData at beginning of iteration %d : \n", iter);
			for(j=0; j<M; ++j) fprintf(filePtr, "%f \t", globalData[j]);
			fprintf(filePtr, "\n");	//printing globalData to file

			for(j=0; j<M; ++j) fprintf(filePtr1, "%f \t", globalData[j]);
                        fprintf(filePtr1, "\n"); //printing globalData to file
		}	
			
		apply_algorithm_red(rank, dx2, &localVec, &rhs);

		MPI_Gather(localVec.data, M_local, MPI_FLOAT, globalData, M_local, MPI_FLOAT, 0, MPI_COMM_WORLD);
		
		MPI_Barrier(MPI_COMM_WORLD);  //want to block so we are getting the exact data
		if(rank == 0){
			fprintf(filePtr, "globalData after red alg. of iteration %d : \n", iter);
			for(j=0; j<M; ++j) fprintf(filePtr, "%f \t", globalData[j]);
			fprintf(filePtr, "\n"); //printing globalData to file

			for(j=0; j<M; ++j) fprintf(filePtr1, "%f \t", globalData[j]);
			fprintf(filePtr1, "\n"); //printing globalData to file
		}		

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
		
                MPI_Barrier(MPI_COMM_WORLD);  //want to block so we are getting the exact data
                if(rank == 0){
                        fprintf(filePtr, "globalData after black alg. of iteration %d : \n", iter);
                        for(j=0; j<M; ++j) fprintf(filePtr, "%f \t", globalData[j]);
			fprintf(filePtr, "\n"); //printing globalData to file

			for(j=0; j<M; ++j) fprintf(filePtr1, "%f \t", globalData[j]);
			fprintf(filePtr1, "\n"); //printing globalData to file
                }  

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
		
 	}
	
	

	if(rank==0){
		fclose(filePtr);
		fclose(filePtr1); //closing files
	}

	// cleanup
 	flag = deallocate_vectorP(&localVec);
 	flag = deallocate_vectorP(&rhs);
	if(rank == 0){
		free(globalData);
	}
 	MPI_Finalize();
	return flag;
};
