This directory contains all our visualization codes. There are two main visualization activities:
## Plot of Error
1. ``` plotError.py ``` -- takes the error output produced by our integration test suite and plots the error over iterations of the Gauss-Seidel parallel implementation for a vector of size 4 with 2 processors. 
## Movie of Gauss-Seidel Updating over Iterations
1. ``` visGSP.c ``` -- Runs Gauss-Seidel in parallel for five iterations and outputs two text files that contain data for how the vector of interest (globalData) changes during the red algorithm and black algorithm. Outputs the two followiung text files: <br> **a.** ```results/change_over_iteration.txt ``` -- prints a human-friendly output of how the vector changes over time <br> **b.** ``` results/COIMatrix.txt ``` -- prints a MATLAB friendly version of the data in ```results/change_over_iteration.txt ```, just without the words.
2.  ``` project2Vis.m ``` -- takes the data output from ```results/COIMatrix.txt``` and makes a movie visualization of how Gauss-Seidel updates the data.
3.  ``` matlabSubmit.sh``` -- submits the MATLAB file above through slurm to make the movie 'gaussSeidelVis.avi', which is located in write/images

