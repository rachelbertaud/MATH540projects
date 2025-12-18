#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <mpi.h>
#include "../code/vector.h"
#include "../code/vectorP.h"
#include "../code/gaussSeidel.h"
#include "../code/gaussSeidelPUtils.h"
#include "../code/laplacian.h"

// keeps track of tests passed, failed, and current test index
void incrementTestCtr(int flag, int *nTestsPassed, int *nTestsFailed, int *testID){
	if(flag == 0){
		*nTestsPassed = *nTestsPassed + 1;
	}
	else{
		*nTestsFailed = *nTestsFailed + 1;
	}
	*testID = *testID + 1;
	return;
};

int test_compare_gauss_seidel_serial_parallel(int testID, int rank, int n_procs) {
	// SERIAL

	int flag = 0;
	
	vector Lap;
	vector x_serial;
	vector b;
	
	int cols = 4;
	int rows = 4;
	int max_iters = 50;
	int i, iter;

	float dx = 1;
	float tol = 0.00001;
	
	flag += init_vector(&Lap, rows, cols);
	flag += init_vector(&x_serial, rows, 1);
	flag += init_vector(&b, rows, 1);

	for (i = 0; i < rows; i++) {
		b.data[i] = 1;
	}

	if (flag != 0) {
		printf("ERROR in test %d ,  initialization issue \n", testID);
		return 1;
	}
	
	for (iter = 0; iter < max_iters; iter++) {
		apply_algorithm(&b, &x_serial, dx);
	}

	// PARALLEL

	int M = 4;
	float dx2 = pow(dx, 2);
	
	int j, rank_iter;
	
	// Initialize guess vector and RHS vector
	vectorP localVec;
	vectorP rhs;

	flag = allocate_vectorP(&rhs, M, MPI_COMM_WORLD);
	flag = allocate_vectorP(&localVec, M, MPI_COMM_WORLD);
	localVec.pad_data = 0;

	flag = initialize_vectorP(&localVec);
	flag = initialize_vectorP(&rhs);
	
	int M_local = localVec.height_local;
	
	int k;
	for (k = 0; k < M_local; k++) {
		rhs.data[k] = 1.0;
	}
	
	// print the data for each process in order
	MPI_Status status;

	// full array (will have space allocated only on root)
	float *globalData;
	if(rank == 0){
		globalData = (float *)calloc(M,sizeof(float));
	}

	for (iter = 0; iter < max_iters; iter++) {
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
 	}

	if (rank == 0 && (fabs(x_serial.data[0] - globalData[0]) > tol ||
		fabs(x_serial.data[1] - globalData[1]) > tol ||
		fabs(x_serial.data[2] - globalData[2]) > tol ||
		fabs(x_serial.data[3] - globalData[3]) > tol)) {
		printf("ERROR in test %d ,  gauss_seidel parallel and serial returned different values \n", testID);
		return 1;
	}

	// cleanup
	flag = deallocate_vectorP(&localVec);
	flag = deallocate_vectorP(&rhs);
   	if(rank == 0){
	   free(globalData);
	}

	if (rank == 0) {
		printf("Test %d passed.\n",testID);
	}
	return 0;
}

int test_gauss_seidel_serial(int testID, int rank) {
	int flag = 0;
	
	vector Lap;
	vector x;
	vector b;
	
	int cols = 4;
	int rows = 4;
	int max_iters = 50;
	int i, iter;

	float dx = 1;
	float tol = 0.00001;
	
	flag += init_vector(&Lap, rows, cols);
	flag += init_vector(&x, rows, 1);
	flag += init_vector(&b, rows, 1);

	for (i = 0; i < rows; i++) {
		b.data[i] = 1;
	}

	if (flag != 0) {
		printf("ERROR in test %d ,  initialization issue \n", testID);
		return 1;
	}
	
	for (iter = 0; iter < max_iters; iter++) {
		apply_algorithm(&b, &x, 1);
	}

	if (fabs(x.data[0] + 2.0) > tol ||
                fabs(x.data[1] + 3.0) > tol ||
                fabs(x.data[2] + 3.0) > tol ||
                fabs(x.data[3] + 2.0) > tol) {
                printf("ERROR in test %d ,  gauss_seidel returned incorrect values \n", testID);
		return 2;
	}

	if (rank == 0) {
		printf("Test %d passed.\n",testID);
	}
	return 0;
}


int test_convergence_of_parallel(int testID, int rank, int n_procs, int max_iters){
	
	int flag; 

	int M = 4;
	float dx = 1.0;
	float dx2 = pow(dx, 2);
	
	int j,k, i, iter, rank_iter;
	   
	// Initialize guess vector and RHS vector
	vectorP localVec;
	vectorP rhs;

	flag = allocate_vectorP(&rhs, M, MPI_COMM_WORLD);
	flag = allocate_vectorP(&localVec, M, MPI_COMM_WORLD);
	localVec.pad_data = 0;

	flag = initialize_vectorP(&localVec); //currently setting all data to 0
	flag = initialize_vectorP(&rhs); //currently setting all data to 0
	
	int M_local = localVec.height_local;

	for (k = 0; k < M_local; k++) {
		rhs.data[k] = 1.0;
	}

    MPI_Status status;

	float *globalData;
	// make global data last to compare each iteration to the previous
	float *globalData_last;
	if(rank == 0){
		globalData = (float *)calloc(M,sizeof(float));
		globalData_last = (float *)calloc(M,sizeof(float)); // will be updated at beignning of each iteration and used to check convergence
	}

	
	int check_c = 0; //convergence indicator 

	for (iter = 0; iter < max_iters; iter++) {
		//saving the pervious' iteration before manipulation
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
			check_c = convergence_checker(globalData, globalData_last, check_c, M); //call function to check convergence, will output indicator (0 no convergence, 1 convergence)
		}
					

		MPI_Bcast(&check_c, 1, MPI_INT, 0, MPI_COMM_WORLD); //broadcast if things are converging or not
		// close file
        if (check_c) break; //if things are converging, all ranks break.
		
		
 	}
	if(rank == 0){
		if(check_c == 0){ //if we never converge, output wrror statement
			printf("ERROR: Algorithm did not converge within max iterations of %d \n", max_iters);
			return 1;
		}
	}
	
	// if we do converge, at what iteration? 
	if(rank == 0){
		printf("Convergence Test Results");
		printf("---------------------------- \n");
		printf("Total iteration count until convergence: %d \n", iter);
	}
	

	
	// cleanup
 	flag = deallocate_vectorP(&localVec);
 	flag = deallocate_vectorP(&rhs);
	if(rank == 0){
		free(globalData);
 		free(globalData_last);
  	}

	// successful exit.
	if (rank == 0) {
            printf("Test %d passed.\n",testID);
    }
	
	return 0;	
}

int test_error_output(int testID, int rank, int n_procs, int max_iters){
	int flag; 

	//open file to print error data into
	FILE *filePtr;
	
        filePtr = fopen("results/error.txt", "w"); // refernced from project one
        if(filePtr == NULL){
                printf("ERROR in opening file in writeToFile \n");
                return 1;
        }	
	//add header to error data file
	fprintf(filePtr, "Error at each iteration \n");

	int M = 4;
	float dx = 1.0;
	float dx2 = pow(dx, 2);
	
	int i, j, iter, rank_iter;
	
	   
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
	// make globalRHS -- this is used to verify out approximation is satifsfactorily close to the true RHS (globalRHS)
	float* globalRHS;
	if(rank == 0){
		globalRHS = (float *)malloc(M*sizeof(float));
		for(int r = 0; r < M; r++){
			globalRHS[r] = 1.0;
		}
	}
	
    // print the data for each process in order
    MPI_Status status;

	// full array (will have space allocated only on root)
	float *globalData;
	if(rank == 0){
		globalData = (float *)calloc(M,sizeof(float));
	}

	
	int done = 0;
	double norm2 = 0; 

	// initalize Lap and rhs_check for later use
	float* Lap;
    float* rhs_check;
	if(rank == 0){
		rhs_check = (float *)calloc(M,sizeof(float));
        Lap = (float *)calloc((M*M),sizeof(float));
	
        flag = build_lap_1D_P(Lap, dx, M); //build Laplacian!
	}

	for (iter = 0; iter < max_iters; iter++) {
		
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
			//multiply Lap and globalData, output is rhs_check
			flag = matrix_multiply_P(Lap, globalData, rhs_check, M);

			// check error between rhs_check and actual rhs (global RHS)
			norm2 = check_error(rhs_check, globalRHS, M, filePtr);
			fprintf(filePtr, "%.10f \n", norm2); // save error data to file
			
			if(fabs(norm2 - 0.0) < 5e-7) done = 1; // if we are within error tolerance, set break indicator to 1
		}
					

		MPI_Bcast(&done, 1, MPI_INT, 0, MPI_COMM_WORLD); //broadcast break indicator
		// close file
        if (done) break; // if done = 1, all ranks break
		
		
 	}
	
	if(rank==0) fclose(filePtr);
	if(rank ==0){
		if(done == 0){ //if we never indicate a good approximation, print an error statement and exit
			printf("ERROR: Algorithm never reached desired error tolerance in the given %d iterations. Check if algorithm converges or increase max iterations \n", iter);
			return 1;
		}
	}
	
	if(rank == 0){
		printf("Error Test Results \n");
		printf("---------------------------- \n");
		printf("Final Convergence Error after %d iterations: %.10e \n", norm2, iter); // referenced class user website for %e call from wisc.edu
		printf("Please refer to results/error.txt for each iteration's  error output and the figure in writeup for their graph. \n");
	}


	
	// cleanup
 	flag = deallocate_vectorP(&localVec);
 	flag = deallocate_vectorP(&rhs);
	if(rank == 0){
		free(globalData);
		free(globalRHS);
		free(Lap);
		free(rhs_check);
  	}

	//Successful exit
	if (rank == 0) {
		printf("Test %d passed.\n",testID);
	}
	
	return 0;

}
// The actual main function that runs all integration tests
int main(int argc, char** argv){
	MPI_Init(&argc, &argv);

	if(argc == 0 || argc > 2){
		printf("Should call as exectutable <max_iters>, where max iters is the maximum amount of iterations for convergence and error tests of parallel Gauss-Seidel Algorithm. \n");
	}
	int max_iters = atoi(argv[1]);

	int rank, n_procs;
	MPI_Comm_size(MPI_COMM_WORLD, &n_procs);
 	MPI_Comm_rank(MPI_COMM_WORLD, &rank);

	// this is a series  of unit tests of making a suite
	int nTestsPassed = 0;
	int nTestsFailed = 0;
	int testID = 0;
	int flag;

	flag = test_gauss_seidel_serial(testID, rank);
	incrementTestCtr(flag, &nTestsPassed, &nTestsFailed, &testID);
	
	MPI_Barrier(MPI_COMM_WORLD);

	flag += test_compare_gauss_seidel_serial_parallel(testID, rank, n_procs);
	incrementTestCtr(flag, &nTestsPassed, &nTestsFailed, &testID);
	
	MPI_Barrier(MPI_COMM_WORLD);

	flag += test_convergence_of_parallel(testID, rank, n_procs, max_iters); 
	incrementTestCtr(flag, &nTestsPassed, &nTestsFailed, &testID);

	MPI_Barrier(MPI_COMM_WORLD);

	flag += test_error_output(testID, rank, n_procs, max_iters);
	incrementTestCtr(flag, &nTestsPassed, &nTestsFailed, &testID);

	MPI_Barrier(MPI_COMM_WORLD);
		
	if (rank == 0) {
		printf("----GAUSS SEIDEL INTEGRATION TESTS----\n");
		printf("---------------SUMMARY----------------\n");
		printf("Tests passed: %d \n",nTestsPassed);
		printf("Tests failed: %d \n",nTestsFailed);
	}

	MPI_Finalize();

	return 0;
}
