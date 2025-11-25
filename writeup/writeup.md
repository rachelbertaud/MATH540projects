Writeup Questions:


Question 0: 

The plan my partner and I used to complete the code of this project was to divide and conquer 
for our suite.c and simulation.c files, and then for everything else we worked together. Gunnar worked on the
suite.c file and Rachel worked on the simulation.c file. We constanlty checked each others work. For everything else,
we collaborated together, for example: (makefiles, plots, writeup. etc...). We made sure each group mate understood the
code the other groupmate wrote to make sure things ran smoothly. We committed very regularly to the github to just 
the main branch whenever any code was modeified and tested.


Question 1:

Our first test case we created was our setup() function. The purpose of this test was to make sure there were
no issues when initializing the suite and material objects. Some of the issues we were testing for were making sure 
the varaibles inside of our suite and material object were actually what they were supposed to be initialized as. The setup
of the test was creating our own initializations of the material and suite objects and testing against them. To make
sure they were initialized correctly, we made tests such as if(thisSuite->nSteps != nSteps) to make sure they were the 
same, and if they were not we would print an error statement. For floats we used 
if(fabs(thisSuite->minBdryVal - minBdryval) > tolerance) to test for any noticeable differences. The expected output of
a correct implementation would be to have no error print statements and to return a flag of 0.

Our second test we created was our suite_valueChecks() function. The purpose of this function was to check the testing 
values of bdryvals, srcIdx, and srcTemp for each simulation. We know each simulation has a differnet combination
of these three values, so we wanted to make sure each simulation was unique and not repeating. We did this by first 
using our setup test to initalize and check our suite and material. We then iterated through each combination of values
and checked the other combinations of values in the simulations ahead. This was done by subtracting the values of the
differing simulations from each other. If the difference was 0 or below tolerance, the check for that value would become 
a 1 (like a boolean). We then test to see if in any instances if all these values are 1, then we have a duplicate.
The expected outcome of this test would be to have no print error statements and for our function to return a flag of 
value 0. If there was an error we would have a print statement that told us so, and also a flag return value of greater than 0.

test 3//

test 4//


Question 2: // change header for title for schedluling type?

![Guided Time series](../results/guided_timeSeries.png)
![Static Time series](../results/static_timeSeries.png)
![Dynamic Time series](../results/dynamic_timeSeries.png)

We see at this point that the temepratrue starts at the boundry value temperature, which makes sense. The heat stays at this temperature for about a half second until then the heat seems to increase quickly. After about a second and a half of the temperature at the point increasing (from about .5 to 2 seconds), the rate of increasing heat quickly dies out and stabilizes. We even see a slight decrease in termperature fomr about a time of 3 seconds to the end. The variability definitely makes sense considering our differing initial conditions. The most obvious difference is our initial starting value of our simulations which comes from our starting boundary temperatures of .1, 5.05, and 10, which explains the 3 differnet starting points in our graphs. The differneces in the lines comes from the differing heat source termperature and x coordinate starting point of our heat source. These different starting points and heats will result in different rates of heat increase for our designated point (xIDHist, yIDHist), explaining the different lines coming from our initial starting temperatures in each plot. 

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

