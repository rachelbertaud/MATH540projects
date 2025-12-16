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

int test_matrix_multiply(int testID){
	int flag = 0;
	
	vector I;
	vector x;
	vector b;

	int cols = 3;
	int rows = 3;
	
    flag += init_vector(&I, cols, rows);
    flag += init_vector(&x, 1, rows);
    flag += init_vector(&b, 1, rows);

	if (flag != 0) {
		printf("ERROR in test %d ,  initialization issue \n", testID);
		return 1;
	}

	int i, j;

	// set values for identity matrix
	for  (i = 0; i < 3; i++) {
		for (j = 0; j < 3; j ++) {
            int index = i * cols + j;
			if (i == j) {
				I.data[index] = 1;
			}
		}
	}

	for (i = 0; i < 3; i++) {
		x.data[i] = i + 1;
	}

	flag += matrix_multiply(&I, &x, &b);
	if (flag != 0) {
		printf("ERROR in test %d , matrix_multiply returned error \n", testID);
		return 2;
	}

	for (i = 0; i < 3; i++) {
		if (x.data[i] != b.data[i]) {
			printf("ERROR in test %d , Ix != x \n", testID);
			return 3;
		}
	}

	printf("Test %d passed.\n",testID);
    return 0;
}

int test_apply_algorithm_red_parallel(int testID){
	int height_local = 4;
	float dx2 = 1.0;
	float tol = 0.00001;

	vectorP localVec;
	vectorP rhs;

	localVec.height_local = height_local; 
	localVec.pad_data = 3.0;
	localVec.data = malloc((height_local)*sizeof(float));

	rhs.height_local = height_local; 
	rhs.data = malloc((height_local)*sizeof(float));
	
	// initialize localVec
	int n_vals = localVec.height_local;
	memset(localVec.data, 0, n_vals*sizeof(float));

	// initialize rhs
	int k;
	for (k = 0; k < height_local; k++) {
		rhs.data[k] = 1.0;
	}
 	
	int flag;
	
	apply_algorithm_red(1, dx2, &localVec, &rhs);

	for (k = 0; k < height_local; k++) {
		printf("entry %d of localVec after applying: %f\n", k, localVec.data[k]);
	}

	if (fabs(localVec.data[0] - 1.0) > tol ||
                fabs(localVec.data[1]) > tol ||
                fabs(localVec.data[2] + 0.5) > tol ||
                fabs(localVec.data[3]) > tol) {
                printf("ERROR in test %d ,  apply_algorithm_red returned incorrect values \n", testID);
		return 1;
    }
	
	printf("Test %d passed.\n",testID);
	return 0;
}

int test_apply_algorithm_black_parallel(int testID){
	int height_local = 4;
	float dx2 = 1.0;
	float tol = 0.00001;

	vectorP localVec;
	vectorP rhs;

	localVec.height_local = height_local; 
	localVec.pad_data = 3.0;
	localVec.data = malloc((height_local)*sizeof(float));

	rhs.height_local = height_local; 
	rhs.data = malloc((height_local)*sizeof(float));
	
	// initialize localVec
	int n_vals = localVec.height_local;
	memset(localVec.data, 0, n_vals*sizeof(float));

	// initialize rhs
	int k;
	for (k = 0; k < height_local; k++) {
		rhs.data[k] = 1.0;
	}
 	
	int flag;
	
	apply_algorithm_black(1, 4, dx2, &localVec, &rhs);

	for (k = 0; k < height_local; k++) {
		printf("entry %d of localVec after applying: %f\n", k, localVec.data[k]);
	}

	if (fabs(localVec.data[0] - 1.0) > tol ||
                fabs(localVec.data[1]) > tol ||
                fabs(localVec.data[2] + 0.5) > tol ||
                fabs(localVec.data[3]) > tol) {
                printf("ERROR in test %d ,  apply_algorithm_red returned incorrect values \n", testID);
		return 1;
    }
	
	printf("Test %d passed.\n",testID);
	return 0;
}

int test_apply_algorithm(int testID){
	int flag = 0;
	
	vector Lap;
	vector x;
	vector b;
	
	int cols = 4;
	int rows = 4;
	int i;

	float dx = 1;
	
	flag += init_vector(&Lap, rows, cols);
	flag += init_vector(&x, rows,  1);
	flag += init_vector(&b, rows, 1);
	
	if (flag != 0) {
		printf("ERROR in test %d ,  initialization issue \n", testID);
		return 1;
	}

	for (i = 0; i < rows; i++) {
		b.data[i] = 1;
	}

	apply_algorithm(&b, &x, 1);

	if (x.data[0] != -0.5 || 
		x.data[1] != -1.0 ||
		x.data[2] != -0.5 ||
		x.data[3] != -0.75) {
		printf("ERROR in test %d ,  apply_algorithm returned incorrect values \n", testID);
                return 2;
        }

	printf("Test %d passed.\n",testID);
	return 0;
}

int test_gauss_seidel(int testID) {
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

        printf("Test %d passed.\n",testID);
	return 0;
}

//testing allocate vector and making sures everything is the size we expect 
int test_allocate_vecP(int testID, int M, int size){

	int rank; 
		
	rank = size - 1; 
		
	int height_local, r0;
 	int flag = 0;
 	int flag_null = compute_subarray_size(M, size, rank, &height_local, &r0);
	
	if(flag_null) printf("Error in compute subarray size within allocate vector unit test \n");
		
	if(height_local != (M/size)){
		flag++;
		printf("ERROR in test %d - Height local not as expected. \n", testID);
		return 1;
	}
	 
	printf("Test %d passed.\n",testID);
	return 0;
}

int test_initVecP(int testID){
	int height_local = 5; 
	vectorP localVec;
	localVec.height_local = height_local; 
	localVec.data = malloc((localVec.height_local)*sizeof(float));
	
	if(localVec.data == NULL){
  	printf("Error allocating image data. \n");
		return 5;
	}
	
	int n_vals = localVec.height_local;
	memset(localVec.data, 0, n_vals*sizeof(float));
 	
	int flag;
	
	if(n_vals != height_local){
		flag += 1; 
		printf("ERROR in test %d - allocation size of data inside local vec not as expected. \n", testID);
		return 1;
	} 
	
	for(int i = 0; i < n_vals; i++){
		if(localVec.data[i] != 0){
			flag += 1;
		}
	}
	
	if(flag > 1){
		printf("ERROR in test %d - error using memset. \n", testID); 
		return 2;
	}
	
	printf("Test %d passed.\n",testID);
	return 0;
}

int test_deallocate(int testID){
	vectorP localVec; 
	localVec.data = malloc((1)*sizeof(float));
	
	if(localVec.data == NULL){
  		printf("Error allocating image data. \n");
		return 5;
	}
	
	int flag_null = deallocate_vectorP(&localVec);
	int flag;

	if(localVec.height_local != 0){
		flag += 1; 
		printf("ERROR in test %d - height local not set to 0. \n", testID);
		return 1;
	}
	
	if(localVec.r0 != -1){
		flag += 1; 
		printf("ERROR in test %d - r0 not set to -1. \n", testID);
		return 2;
	}
	
	if(localVec.comm != MPI_COMM_NULL){
		flag += 1; 
		printf("ERROR in test %d - MPI comm not set to null. \n", testID);
		return 2;
	}
		
	if(localVec.data != NULL){
		flag += 1; 
		printf("ERROR in test %d - data not set to null. \n", testID);
		return 3;
	}	
	printf("Test %d passed.\n",testID);
	return 0;
	
}

int test_inject(int testID){
 	vectorP localVec;
	localVec.data = malloc((5)*sizeof(float));
	float* data = malloc((5)*sizeof(float));
	
	if(localVec.data == NULL){
  		printf("Error allocating image data. \n");
		return 5;
	}
	
	if(&data == NULL){
  		printf("Error allocating image data. \n");
		return 6;
	}
	memset(localVec.data, 0, 5*sizeof(float));
	for(int j = 0; j < 5; j++) data[j] = 1.0;
	
	int flag = 0;
	for(int j=0; j<5; ++j){
		localVec.data[j] = data[j];
		if(fabs(localVec.data[j] - 1.0) > 5e-5){
			flag += 1;
		}
 }
	if(flag != 0){
		printf("ERROR in test %d - error injecting data at %d indices. \n", testID, flag);
		return 1; 
	}
	
	printf("Test %d passed.\n",testID);
	return 0;
}

// The actual main function that runs all tests
int main(){
	// this is a series  of unit tests of making a suite
	int nTestsPassed = 0;
	int nTestsFailed = 0;
	int testID = 0;
	int flag;


	flag = test_matrix_multiply(testID);
	incrementTestCtr(flag, &nTestsPassed, &nTestsFailed, &testID);

	flag += test_apply_algorithm(testID);
	incrementTestCtr(flag, &nTestsPassed, &nTestsFailed, &testID);

	flag += test_apply_algorithm_red_parallel(testID);
	incrementTestCtr(flag, &nTestsPassed, &nTestsFailed, &testID);

	flag += test_apply_algorithm_black_parallel(testID);
	incrementTestCtr(flag, &nTestsPassed, &nTestsFailed, &testID);

	flag += test_gauss_seidel(testID);
	incrementTestCtr(flag, &nTestsPassed, &nTestsFailed, &testID);

	flag += test_allocate_vecP(testID, 50, 2); //<test id, M, size>
	incrementTestCtr(flag, &nTestsPassed, &nTestsFailed, &testID);
		
	flag += test_initVecP(testID);
	incrementTestCtr(flag, &nTestsPassed, &nTestsFailed, &testID);
		
	flag += test_deallocate(testID);
	incrementTestCtr(flag, &nTestsPassed, &nTestsFailed, &testID);
		
	flag += test_inject(testID);
	incrementTestCtr(flag, &nTestsPassed, &nTestsFailed, &testID);
		
	printf("----GAUSS SEIDEL UNIT TESTS----\n");
	printf("------------SUMMARY------------\n");
	printf("Tests passed: %d \n",nTestsPassed);
	printf("Tests failed: %d \n",nTestsFailed);

	return 0;
}
