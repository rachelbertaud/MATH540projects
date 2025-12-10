#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "vector.h"

int apply_algorithm(vector *rhs, vector *target_vec, float dx) {
    int i, j;

    float dx2 = pow(dx, 2);
    
    // red
    for(i=0; i < target_vec->Ny - 1; i+=2)
    {
        if (i == 0) {
            target_vec->data[i] = -0.5*(dx2*rhs->data[i]-target_vec->data[i+1]);
        }
        else {
            target_vec->data[i] = -0.5*(dx2*rhs->data[i]-target_vec->data[i-1]-target_vec->data[i+1]);
        }
    }
    // black 
    for(j=1; j < target_vec->Ny; j+=2)
    {
        if (j == target_vec->Ny - 1) {
            target_vec->data[j] = -0.5*(dx2*rhs->data[j]-target_vec->data[j-1]);
        }
        else {
            target_vec->data[j] = -0.5*(dx2*rhs->data[j]-target_vec->data[j-1]-target_vec->data[j+1]);
        }
    }
}

int matrix_multiply(vector *A, vector *target_vec, vector *result_vec) {
    int i, j;

    for (i = 0; i < target_vec->Ny; i++) {
        result_vec->data[i] = 0;
        for (j=0; j < A->Nx; j++) {
            // compute index in matrix
            int index = i * A->Ny + j;

            result_vec->data[i] += A->data[index] * target_vec->data[j];
        }
    }

    return 0;
}

int check_convergence(vector *lap, vector *guess, vector *RHS) {
    vector result;

    int resultLength = lap->Ny;

    init_vector(&result, 1, resultLength);

    matrix_multiply(lap, guess, &result);

    // check norm of result - RHS
}
