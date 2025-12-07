#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "vector.h"

int apply_algorithm_serial(vector *RHS, vector *x, float dx) {
    int i, j;

    float dx2 = pow(dx, 2);
    
    // red
    for(i=0; i < x->length; i+=2)
    {
        x[i] = -0.5*(dx2*RHS->data[i]-x->data[i-1]-x->data[i+1]);
    }
    // black 
    for(j=1; j <= x->length; j+=2)
    {
        x[j] = -0.5*(dx2*RHS->data[j]-x->data[j-1]-x->data[j+1]);
    }
}

int matrix_multiply_serial(matrix *lap, vector *guess, vector *result) {
    int i, j;

    for (i = 0; i < guess->length) {
        result->data[i] = 0;
        for (j=0; j < Lap->columns; j++) {
            // compute index in matrix
            index = // some combination of i and j

            result->data[i] += lap->data[index] * guess->data[j];
        }
    }
}

int check_convergence(matrix *Lap, vector *guess, vector *RHS) {
    
}