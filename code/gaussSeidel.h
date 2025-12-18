#ifndef __GAUSSSEIDEL_H__
#define __GAUSSSEIDEL_H__

typedef struct vector_struct vector;

int apply_algorithm(vector *rhs, vector *target_vec, float dx);

int matrix_multiply(vector *A, vector *target_vec, vector *result_vec);

#endif