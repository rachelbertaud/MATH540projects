#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <mpi.h>
#include "../code/vector.h"
#include "../code/vectorP.h"
#include "../code/gaussSeidel.h"
#include "../code/gaussSeidelPUtils.h"
#include "../code/laplacian.h"

int test_gauss_seidel_serial(int testID) {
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