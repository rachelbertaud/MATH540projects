Once integration tests are run, this folder will contain the following: 

Produced after running VisGSP: 
1. ``` COIMatrix.txt ``` - Reproduction of ``` change_over_iterations.txt ``` for ease of upload to MATLAB to make the visualization video.
2. ``` change_over_iterations.txt ``` - Human-friendly list of how Gauss Seidel changes the vector globalData over each iteration.

Produced after running integration test suite: 
1. ``` error.txt ``` - For each iteration of the Gauss-Seidel algorithm, the resultant vector (globalData) is multiplied by a Laplacian. That result is then compared to the excepted results (rhs) using norm2 error. This lists the error output for each iteration until it is below an error tolerance.
