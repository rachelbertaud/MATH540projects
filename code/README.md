# Description of Files in Code Directory

`gaussSeidel.c` -- Contains the required methods for executing the Gauss-Seidel algorithm to solve the Poisson problem in serial. 
`gaussSeidel.h` -- Header file for `gaussSeidel.h`. 
`gaussSeidelP.c` -- Contains the `main()` method for executing Gauss-Seidel algorithm to solve the Poisson problem in parallel, start to finish. 
`gaussSeidelPUtils.c` -- Contains utility methods used by `gaussSeidelP.c` to apply the Gauss-Seidel algorithm.
`gaussSeidelPUtils.h` -- Header file for `gaussSeidelPUtils.c`. 
`laplacian.c` --  Contains the required methodology for constructing a 1D Laplacian matrix in the form of a flattened vector for the serial and parallel implementations of Gauss-Seidel.
`laplacian.h` -- Header File for 'laplacian.c'
`strong_scaling.sh` -- Executes a strong scalability test, checking the performance of the `main()` method of `gaussSeidelP.c` with 1, 2, 4, and 8 processes.
`vector.c` -- Contains methods for vector operations in serial.
`vector.h` -- Header file for `vector.c`. Defines the `vector` struct. 
`vectorP.c` -- Contains the required methods for vector operations and executing thte Gauss-Seidel algorithm to solve the Poisson problem in parallel.
`vectorP.h` -- Header file for 'vectorP.c'
