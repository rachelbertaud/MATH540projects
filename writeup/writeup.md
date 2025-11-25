Writeup Questions:


 ## Question 0: 

The plan to jointly develop the code of this project was to divide and conquer 
for the suite.c and simulation.c files, and then for everything else we worked together. Gunnar worked on the
suite.c file and Rachel worked on the simulation.c file. We constanlty checked each others work, and pushed/pulled rather frequently.  \
\
For everything else, we collaborated together, specifically on the Makefiles, plots, writeup. etc.. Once the main code was written, we got together to look at the remaining work and split it up based on interest, but worked together on developing ideas and plans for the tasks. We made sure each group mate understood the code the other groupmate wrote to make sure things ran smoothly.\
\
We committed very regularly to the repository to the main branch whenever any code was modeified and tested. We did not utilize development branches. It worked out that neither of us were working at the same exact time, so there was a continuity of work flow that appear naturally.


## Question 1:
Each of the test cases require a setup of material and suite, so we made on function called setup. This function initialized a material type and a suite type with user defined values that mimicked the values we used in the pointsim tests. This function had an atlernative purpose of ensuring that there were no issues when initializing the suite and material objects generally.\
\
Our first unit tests was called suite_init_test, and this test had the purpose of insuring that the materials suite was initializing with the values we expected.
To make sure they were initialized correctly, we made tests such as 
```
if(thisSuite.nSteps != nSteps)
```
the values at the independent memroy addresses were the same, and if they were not we would print an error statement and it would flag. For the floats we used tests such as 
```
if(fabs(thisSuite->minBdryVal - minBdryval) > tolerance)
```
to test for any noticeable differences, were tolerance was typically defined as $1 \times 10^{-5}$. This was to ensure that even with general floating point error, the values were approximately equal. Similarly, if there was more than a floating poiunt error, we print an error statement and it would flag. We did this for every single input to init_suite, so that we could be more confident in what our suites were running with. 
The expected output of a correct implementation would be to have no error print statements and to return a flag of 0, which tells us that everything initalized properly and as expected. \
\
The second unit test we created was our suite_valueChecks() function. The purpose of this function was to check the testing values of bdryvals, srcIdx, and srcTemp for each simulation. We know each simulation has a different combination of these three values, so we wanted to make sure each simulation was unique and not repeating. We made our test by first using our setup test to initalize and check our suite and material. We then iterated through each combination of values and checked the other combinations of values in the simulations ahead. This was done by subtracting the values of the differing simulations from each other. If the difference was 0 or below tolerance, the check for that value would become a 1 (like a boolean). We then test to see if in any instances if all these values are 1, then we have a duplicate. The expected outcome of this test would be to have no print error statements and for our function to return a flag of value 0. If there was an error we would have a print statement that told us so, and also a flag return value of greater than 0. If implemented correctly, this would verify that our suites were initalizing simulations with combinations of these values, as expected, and have no repeates, meaning each simulation was unique and not a waste.\
\
The third unit test we created had the goal of verifying our heat distribution system was working as expected. We made our test by first using our setup test to initalize and check our suite and material. Then, we manually initalized the source and boundary temperatures of the suite to be equivalent, using the function input variable we defined as "temp_check". By doing this, there should be no variation in temperature across the material, and the derivatives would be zero. If we saw a fluxuation in  maximum temperature or mean, it would suggest that there is either an issue with our heat equations or an issue with our definition of the source and boundary temperatures. Note that the maximum value and mean should then equivalent to temp_check, since we have no input of heat into the system. Thus we define our test as, 
```
fabs(thisSuite.meanTemp[0] - temp_check) || fabs(thisSuite.maxTemp[0] - temp_check) > tolerance),
```
where tolerance was defined as $1 \times 10^{5}$. By doing this, our test confirms either that our system works as expected, or that there are issues such as those described above. If the statement above is true, our test outputs a print of an error message and a flag. The expected output for a correct implementation would be no print statement as a flag of 0. \
\
Our fourth and final unit test worked similarly to test number 3, however this test confirmed that for the general simulation, the maximum temperature was equivalent to the source temperature. Note that for the simulations of interest in this project, our boundary temperatures are always less than the source temperature. Then, if the heat equation held, the source tempreature would be the maximum temperature achieved by the simulation, else there wuld be an external and unseen positive flux of heat in the system. In other words, we expect the heat to dissipate through the system. We made our test by first using our setup test to initalize and check our suite and material. Then, similarly to above, we investigated if 
```
fabs(thisSuite.srcTemp[0] - thisSuite.maxTemp[0]) > tolerance,
```
where tolerance was defined as $1 \times 10^{5}$. By doing this, our test confirms either that our system works as expected, or that there are issues such as those described above. If the statement above is true, our test outputs a print of an error message and a flag. The expected output for a correct implementation would be no print statement as a flag of 0. 

## Question 2: // change header for title for schedluling type?

![Guided Time series](../results/guided_timeSeries.png)
![Static Time series](../results/static_timeSeries.png)
![Dynamic Time series](../results/dynamic_timeSeries.png)

### a)
We see at at $t = 0 $s the temperature starts at the boundry value temperature, which is what each value is initalized at. This follows our epxectations of the suite, given the different initial boundary values distributed equally between our minimum ($0.1$) and our maximum ($10$). These values are discussed more in part b. The  termpature stays constant until $t = 0.5 s$, where it then begins to increase quickly. After $ t \approx 2 $s, the rate of increase quickly dies out and stabilizes. We even see a slight decrease in temperature from about a time of $ t =3 $s to the end. The variability definitely makes sense considering our differing initial conditions. 
### b) 
The most obvious difference is our initial starting value of our simulations which comes from our starting boundary temperatures of $.1, 5.05,$ and $10$, which explains the 3 different starting points in our graphs. The differences in the lines comes from the differing heat source termperatures and $x$-coordinate starting point of our heat source. Recall that our suite goes through a combination of all of these, and sources closer to the boundarys of our domain will effect the temperature of the overall material less than sources near the center of the material. These different starting points and heats will result in different rates of heat increase for our designated point (xIDHist, yIDHist), explaining the different lines coming from our initial starting temperatures in each plot. 

Question 3:



Question 4:

![Weak Scaling Time Plot](fig/scalability.png)

Looking at our weak scalability testing times, each scheduling time takes about 6 seconds to complete our heat simulation with one thread. Each time we double our threads, our time to complete the ehat simulation goes down. For 2 threads it took
about 3.9 seconds on average. For 4 threads it took about 3 seconds on average. For 8 threads it took about 2.6 seconds
on average. For 16 threads it took about 2.4 seconds on average. Finally, for 32 threads it took about 2.3 seconds on
average. This makes sense as the more threads we have the less time it should theoretically take to complete our heat 
simulation. 

![Weak Scaling Efficiency Plot](fig/efficiency.png)

For our weak scalibiliy efficiency, we see another downward trend with our graph. This tells us that our threads
are becoming less efficient the more we add. For exmaple at 1 thread we had a efficiency of 1. At 2 we had an efficiency
of about .8. At 4 we had an efficiency of about .55. At 8 we had an efficiency of about .3. At 16 we had an efficiency of about .17. Finally, at 42 we had an efficiency of about .08. At the end with 32 threads, this tells us that our thread sare only about .08 times as efficient as our original 1 thread simulation.


Question 5:


Question 6:


Question 7:

