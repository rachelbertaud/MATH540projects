# Description of Files in Code Directory
Number in no particular order.

1. `gaussSeidel.c` -- Contains the required methods for executing the Gauss-Seidel algorithm to solve the Poisson problem in serial.
2. `gaussSeidel.h` -- Header file for `gaussSeidel.h`.
3. `gaussSeidelP.c` -- Contains the `main()` method for executing Gauss-Seidel algorithm to solve the Poisson problem in parallel, start to finish. 
4. `gaussSeidelPUtils.c` -- Contains utility methods used by `gaussSeidelP.c` to apply the Gauss-Seidel algorithm.
5. `gaussSeidelPUtils.h` -- Header file for `gaussSeidelPUtils.c`.
6. `laplacian.c` --  Contains the required methodology for constructing a 1D Laplacian matrix in the form of a flattened vector for the serial and parallel implementations of Gauss-Seidel.
7. `laplacian.h` -- Header File for 'laplacian.c'
8. `strong_scaling.sh` -- Executes a strong scalability test, checking the performance of the `main()` method of `gaussSeidelP.c` with a constant size for the unknown vector and a varying number of processes.
9. `weak_scaling.sh` -- Executes a weak scalability test, checking the performance of the `main()` method of `gaussSeidelP.c` with varying sizes for the unknown vector and a varying number of processes.
10. `vector.c` -- Contains methods for vector operations in serial.
11. `vector.h` -- Header file for `vector.c`. Defines the `vector` struct.
12. `vectorP.c` -- Contains the required methods for vector operations and executing thte Gauss-Seidel algorithm to solve the Poisson problem in parallel.
13. `vectorP.h` -- Header file for 'vectorP.c'
14. `slurm-strong.out` -- Contains results from the strong scalability test.
15. `slurm-weak.out` -- Contains results from the weak scalability test.
16. `test.sh` -- Executes unit and integration tests. 
17. `scriptsForVisualization` -- Contains required scripts for visualizing results. 
