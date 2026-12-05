# Heat Equation Simulation Project, Part 1
### MATH 440/540, Fall 2025

##### Code and Final Writeup Due:
11:59 PM MT, Tue. Nov. 25, 2025 in GitHub repository

### Collaboration and References
All work you submit must be your own. You and your partner are expected to contribute approximately equal amounts of code to your shared GitHub repository. You are allowed to seek help from teaching staff. You may discuss concepts and share references with classmates other than your partner, but may not share code (or detailed pseudocode that closely resembles real syntax). You must list every classmate you discussed the project with in your references.md file, along with all references you looked up. 

### Introduction to simulation suites

The following pseudocode describes a serial heat equation simulation using a finite difference simulation (see slides from Nov. 4):

```
Initialize the initial temperature state as the prior state 
Record a snapshot of the initial wavefield at time index i = 0
For each time step i = 1, 2, ..., nSteps: 
    For each row k:
        For each column j:
        	If a boundary point:
        		update the current state at k,j to be B
            If an interior point: 
            	update the current state at k,j as a stencil operation on the prior state
    Copy the current state values into the prior state array
    If i mod stepsPerCheckPt is 0, record a snapshot of the prior state array
```

If you're curious and want more info on how to derive finite difference approximations from Taylor series, check out [these notes](https://www.math.ubc.ca/~peirce/M257_316_2012_Lecture_8.pdf).


In this part of the project you will perform many heat simulations organized into a suite of simulations. Each openmp thread will be assigned a subset of simulations to run. Each simulation in the suite will initially have just a constant temperature field (boundary matching that background) with a single source point. The suite will have many simulations with different boundary conditions, with different initial temperatures for that source point, and different x-locations of the source point (y-location of source will be the same in all simulations). Running such a suite of simulations can help engineers or scientists calculate the range of possible outcomes (temperature distributions) when they may not have much control over the initial conditions of a system. See slides and introduction to this part of the project in class Nov. 4 for more information.



### Deliverables

Go to the link on the Canvas assignment to get the starting GitHub repository. Form a team with a different name than past teams.

For the coding portion of this assignment, you will create the following code and produce a markdown writeup with references, all due Nov. 25 through GitHub. An initial push of at least 30 lines of code should be in your GitHub repository by Nov. 11. A 24 hr grace period applies to each part (10% off if submitted during grace period). No files other than the files initially provided and the files listed below should be submitted, and you must use the exact filename spelling and organization described here. 
1. **Makefile** (provided, you'll edit)
2. **weak\_static.sh** (provided, you'll edit)
3. **weak\_dynamic.sh** (provided, you'll edit)
4. **weak\_dynamic.sh** (provided, you'll edit)
5. **README.md** (provided, no edits needed)
6. **writeup/writeup.md** (not provided) where you'll put your writeup 
7. **writeup/references.md** (not provided) where you'll list all your references and any collaborators you discussed the project with
8. **writeup/README.md** (provided, no edits needed)
9. **writeup/fig/README.md** (provided, no edits needed)
10. **writeup/fig/scalability.png** (not provided) showing timing of your results at multiple scales using 3 scheduling schemes
11. **writeup/fig/efficiency.png** (not provided) showing timing of your results at multiple scales using 3 scheduling schemes
12. **writeup/fig/maxs.png** and **writeup/fig/means.png** (not provided) showing distribution of the maxima and means of your simulations
13. **writeup/fig/static\_timeSeries.png**,  **writeup/fig/dynamic\_timeSeries.png** ,  **writeup/fig/guided\_timeSeries.png** (3 files, not provided) showing the histories of temperatures at the same point under different initial conditions for the various
14. **test/README.md** (provided, no edits needed)
15. **test/plotTimeSeries.py** (provided, you'll edit) python script to plot the time series - can be run on Wendian or your own computer
16. **test/plotScalability.py** (not provided, you'll create) python script to plot the scalability timing results and efficiency results  - can be run on Wendian or your own computer
17. **test/plotMaxMean.py** (provided, you'll edit) python script to plot histograms of the max and mean values of many simulations - can be run on Wendian or your own computer
18. **test/pointSim.c** (provided, you'll modify) main program to run certain simulation suites
19. **test/unitTestSuite.c** (not provided) main program you'll write with 4 unit tests of the suites
20. **test/unitTestMat.c** (provided from part 1, you decide if modification needed)
21. **test/unitTestCheckPt.c** (provided from part 1, you decide if modification needed)
22. **test/unitTestSim.c** (provided from part 1, you decide if modification needed)
23. **results/README.md** (provided, no edits needed)
24. **results/slurm-static.out**, **results/slurm-dynamic.out**, **results/slurm-guided.out** (not provided, you'll need to rename from auto-assigned names)
25. **obj/README.md** (provided, no edits needed)
26. **code/README.md** (provided, no edits needed)
27. **code/checkPt.c** (provided, no edits needed)
28. **code/checkPt.h** (provided, no edits needed)
29. **code/material.c** (provided, no edits needed)
30. **code/material.h** (provided, no edits needed)
31. **code/simulation.c** (provided, you will modify)
32. **code/simulation.h** (provided, no edits needed)
33. **code/suite.c** (provided, you will modify)
34. **code/suite.h** (provided, no edits needed)
35.  Your GitHub repository will be reviewed to ensure you met the first push deadline and *committed code at least 8 times* throughout. Don't forget to push so the code is available remotely.

Note: only the files listed above should be pushed to your GitHub repository. No executable files or output data should be committed.

### Instructions

1. Implement the following functions and structs. You must include some error checking where appropriate (e.g. is this a reasonable input value? are only positive integers allowed?).
	* In the initializeSuite() function of suite.c, fill in thisSuite's bdryVal, srcIdxX and srcTemp arrays. You'll have nBdryVals * nSrcX * nSrcTemps simulations, spanning all combinations of boundary values from minBdryVal to maxBdryVal, of source point indices from minSrcIdxX to maxSrcIdxX, and of source point initial temperatures from minSrcTemp to maxSrcTemp. 
	* In the wholeSimulation() function of suite.c, fill in the part of the function to initialize the simulation, both the associated check points (space and time), run the simulation of interest (also recording mean and max, and time series at point of interest for the suite). Assume the suite has already been fully initialized before wholeSimulation() is called.
	* In the wholeSimulation() function of suite.c, fill in the part of the function to write the time series at the point of interest to a file (using functions in checkPt.h/c).
	* In the runSuiteStatic() function of suite.c, fill in the portion of code to loop over all simulations in the suite, to print the simulation and thread number if in verbose mode (verbose = 0 means don't print this, verbose =  1 means do print this), and actually run each of those simulations. Parallelize this using OpenMP with static scheduling. Each simulation should add its output to the flag output value. Similarly fill in runSuiteDynamic() using dynamic scheduling, and runSuiteGuided() with guided scheduling.
	* In the runSim() function of simulation.c, add the initialization of a checkpointing structure to record the whole time series of temperature values at row yID, column xID in the material. 
	* Each simulation needs to record the max temperature over all space and time, and the mean temperature over all space and time. In the runSim() function of simulation.c, add code to update the max, and to add onto the mean. This should be done before the first step of the simulation, and again after each step. Note that code is provided at the bottom of the function to normalize the mean.

2. You are provided some initial unit tests of your serial simulation in your test subdirectory (test/unitTestMat.c, test/unitTestSim.c, test/unitTestCheckPt.c). Add corresponding rules to the Makefile so that these can be built and run with the oldTest rule. Make sure that the basics of materials, check points, and simulation structs still work by ensuring the provided (old) tests pass.

3. Design and implement at least 4 of your own unit tests in test/unitTestSuite.c to check that the suite structs behave as you would expect. Add comments to the top of each test to explain the purpose and setup. Add corresponding rules in the Makefile so that these tests can be built and run automatically with the newTest rule. You must be able to describe the logic behind these tests in your writeup. Remember that it is just as easy to have a bug in your test as it is a bug in the code you are testing. How do you know that your test is implemented correctly? 


4. Grab an interactive session with 4 threads. 
	* Run the simulation suite defined in test/pointSim.c using the buildPointSim and runPointSimX rules (where X is Static Dynamic or Guided). These runs will produce time series at the point of interest (as defined in pointSim.c) and save them in text files in the results subdirectory. 
	* In test/plotTimeSeries.py, write a Python script that plots all of the time series done by simulations of a particular scheduling scheme. This should be a single plot with many lines using the plt.plot() function. It must include a title, x and y axis labels that clearly state what the plot represents. This python script should take 2 arguments: the first one is a scheduling parameter (0,1,2 indicating which scheme, same as the scheduling parameter in pointSim.c), and the second one is the number of time steps. You can run this either on Wendian or on your own computer to generate the figures, provided the appropriate input files. 
	* In test/plotMaxMean.py, write a Python script that reads the means and maxes output by your simulations in the results subdirectory, and plots a histogram of all the mean values in writeup/fig/means.png, and a separate plot that's a histogram of all the max values in writeup/fig/maxs.png. These distributions should be identical regardless of scheduling schemes, so you can use this to verify that this is the case. Write a rule in the Makefile to run this script. You can run this either on Wendian or on your own computer to generate the figures, provided the appropriate input files. 

5.  Write three job submission scripts in weak\_dynamic.sh, weak\_static.sh and weak\_guided.sh. These should each request a 10 minute job with 32 openmp threads on a single node in the normal queue using our class's allocation. They should print "Running dynamic/static/guided weak scaling test," print "Job ran on: " followd by the node name. They should purge all modules then load gcc (default version), then build the pointSim.c program. Then they should perform a weak scalability test with 1, 2, 4, 8, 16, and 32 threads. They should print "Run pointSim with # threads" where # is replaced with the number of OpenMP threads. This weak scalability test should modify the number of source temperatures to be 4 times the number of threads. The number of boundary temperatures to check should be held constant at 3. In each script, the appropriate parFlag argument should be used to indicate static, dynamic or guided parallelism of the suite. At the beginning and end of the for loop, the script should print the time/date. 
	* After running your scalability tests, manually save the slurm output files as slurm-dynamic.out, slurm-static.out, and slurm-guided.out. 
	* Create test/plotScalability.py, where you will write a python script that gets your scalability results for all three of the scheduling schemes (either copy paste each time from slurm files into your .py file or automatically read from those files, your choice). It should then make a plot of the three schemes times (vertical axis) versus number of threads (horizontal axis) using a log10-log10 scale, then saves it in writeup/fig/scalability.png. Similarly, make a plot of efficiency (vertical axis) versus number of threads (horizontal axis) on log10-log10 scale, then saves it in writeup/fig/efficiency.png. Use a legend to differentiate between the three scheduling schemes' times, and include x-axis, y-axis labels and title so the interpretation is clear to anyone. It is fine if this runs on either Wendian or on your own computer. 

6. Answer the writeup questions below in **writeup/writeup.md** and include all references and collaborators you discussed the project with in **writeup/references.md**.

7. **Submit:** You should have been committing code changes regularly. You will lose points on your grade if your repo contains any executable files or more figures than the ones requested in the writeup. Be sure those changes are pushed to GitHub via the status and log git commands(be sure to double check GitHub website at final submission).

### Writeup Questions
0. Describe the plan that you and your partner have agreed upon for jointly developing the code. Who is expected to try each portion first? How often will you pull/push to your shared GitHub repository? Will you use development branches and merge at certain points, or just the main branch? 
1. Describe each test case that you made up. For each of your 4 new test cases, briefly answer the following questions:
    1a. What were the possible issues you were trying to check for?
    1b. What is the setup of the test, and expected output for a correct implementation? 
2. Include the three time series visuals as figures in your writeup here. They should be the same. 
	2a. What observations to you have about the way temperatures change over time at this point? 
	2b. How does the variability of simulations make sense given the initial conditions tested by your suite?  
3. Include the histogram plots for means and maxes for your static simulation suite (should be same for all three scheduling schemes). How do you interpret these results? That is, why do they make sense given what you know from part 1 about how heat diffuses and your simulation suites' initial conditions? 
4. Include the plots of your weak scalability test's times and efficiency. Write an explanation in plain English of how you interpret these results. 
5. First look at the smaller scale results in timing and efficiency (1-8 threads). Do you see any differences or trends in the timing/efficiency between the three scheduling schemes? If so, what might explain these differences? Is there any connection to the memory hierarchy structure based on the simulation size? 
6. Now look at how/whether results change as you move to 16-32 threads. What proportion of the node are you using at these scales? Do you see any impact in your efficiency/timing? Does this change the trends between scheduling schemes (compared to smaller scale)?
7. (no points designated, but this helps you maximize partial credit) If you believe your code still has any bugs, you must describe them here so that we can attempt to evaluate your work for partial credit. Which of your test cases shows these bugs? How would you expect the outputs of these test cases change were your code to be fixed? Which lines of code do you believe contain the bug? How have you attempted to fix this portion of code?



### Rubric
* (5 pts) First commit/push to GitHub
* (5 pts) Appropriate use of GitHub including at least 8 commits over course of project, with clear and concise comments describing commits, and approximately even distribution of contributions by each partner
* (60 pts) Code correctness - will be judged based on provided tests as well as a variety of additional test cases. Note: the grader must be able to use scripts to automatically compile and run your code on Cascades for you to receive credit.
* (10 pts) Coding clarity, organization and comments
* (20 pts) Writeup with requested figures, collaborators and references

