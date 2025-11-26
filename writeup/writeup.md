Writeup Questions:


 ## Question 0: 

The plan to jointly develop the code of this project was to divide and conquer 
for the suite.c and simulation.c files, and then for everything else we worked together. Gunnar worked on the
suite.c file and Rachel worked on the simulation.c file. We constanlty checked each others work, and pushed/pulled rather frequently.  

For everything else, we collaborated together, specifically on the Makefiles, plots, writeup. etc.. Once the main code was written, we got together to look at the remaining work and split it up based on interest, but worked together on developing ideas and plans for the tasks. We made sure each group mate understood the code the other groupmate wrote to make sure things ran smoothly.

We committed very regularly to the repository to the main branch whenever any code was modeified and tested. We did not utilize development branches. It worked out that neither of us were working at the same exact time, so there was a continuity of work flow that appear naturally.


## Question 1:
Each of the test cases require a setup of material and suite, so we made on function called setup. This function initialized a material type and a suite type with user defined values that mimicked the values we used in the pointsim tests. This function had an atlernative purpose of ensuring that there were no issues when initializing the suite and material objects generally.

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
The expected output of a correct implementation would be to have no error print statements and to return a flag of 0, which tells us that everything initalized properly and as expected. 

The second unit test we created was our suite_valueChecks() function. The purpose of this function was to check the testing values of bdryvals, srcIdx, and srcTemp for each simulation. We know each simulation has a different combination of these three values, so we wanted to make sure each simulation was unique and not repeating. We made our test by first using our setup test to initalize and check our suite and material. We then iterated through each combination of values and checked the other combinations of values in the simulations ahead. This was done by subtracting the values of the differing simulations from each other. If the difference was 0 or below tolerance, the check for that value would become a 1 (like a boolean). We then test to see if in any instances if all these values are 1, then we have a duplicate. The expected outcome of this test would be to have no print error statements and for our function to return a flag of value 0. If there was an error we would have a print statement that told us so, and also a flag return value of greater than 0. If implemented correctly, this would verify that our suites were initalizing simulations with combinations of these values, as expected, and have no repeates, meaning each simulation was unique and not a waste.

The third unit test we created had the goal of verifying our heat distribution system was working as expected. We made our test by first using our setup test to initalize and check our suite and material. Then, we manually initalized the source and boundary temperatures of the suite to be equivalent, using the function input variable we defined as "temp_check". By doing this, there should be no variation in temperature across the material, and the derivatives would be zero. If we saw a fluxuation in  maximum temperature or mean, it would suggest that there is either an issue with our heat equations or an issue with our definition of the source and boundary temperatures. Note that the maximum value and mean should then equivalent to temp_check, since we have no input of heat into the system. Thus we define our test as, 
```
fabs(thisSuite.meanTemp[0] - temp_check) || fabs(thisSuite.maxTemp[0] - temp_check) > tolerance),
```
where tolerance was defined as $1 \times 10^{-5}$. By doing this, our test confirms either that our system works as expected, or that there are issues such as those described above. If the statement above is true, our test outputs a print of an error message and a flag. The expected output for a correct implementation would be no print statement as a flag of 0. 

Our fourth and final unit test worked similarly to test number 3, however this test confirmed that for the general simulation, the maximum temperature was equivalent to the source temperature. Note that for the simulations of interest in this project, our boundary temperatures are always less than the source temperature. Then, if the heat equation held, the source tempreature would be the maximum temperature achieved by the simulation, else there wuld be an external and unseen positive flux of heat in the system. In other words, we expect the heat to dissipate through the system. We made our test by first using our setup test to initalize and check our suite and material. Then, similarly to above, we investigated if 
```
fabs(thisSuite.srcTemp[0] - thisSuite.maxTemp[0]) > tolerance,
```
where tolerance was defined as $1 \times 10^{-5}$. By doing this, our test confirms either that our system works as expected, or that there are issues such as those described above. If the statement above is true, our test outputs a print of an error message and a flag. The expected output for a correct implementation would be no print statement as a flag of 0. 

## Question 2:

![Guided Time series](../results/guided_timeSeries.png)
![Static Time series](../results/static_timeSeries.png)
![Dynamic Time series](../results/dynamic_timeSeries.png)

### a)
We see at at $t = 0 s$ the temperature starts at the boundry value temperature, which is what each value is initalized at. This follows our epxectations of the suite, given the different initial boundary values distributed equally between our minimum ($0.1$) and our maximum ($10$). These values are discussed more in part b. The  temperature stays constant until $t = 0.5 s$, where it then begins to increase quickly. After $t \approx 2 s$, the rate of increase quickly dies out and stabilizes. We even see a slight decrease in temperature from about a time of $t=3 s$ to the end. The variability definitely makes sense considering our differing initial conditions. 
### b) 
The most obvious difference is our initial starting value of our simulations which comes from our starting boundary temperatures of $.1, 5.05,$ and $10$, which explains the 3 different starting points in our graphs. The differences in the lines comes from the differing heat source termperatures and $x$-coordinate starting point of our heat source. Recall that our suite goes through a combination of all of these, and sources closer to the boundarys of our domain will effect the temperature of the overall material less than sources near the center of the material. These different starting points and heats will result in different rates of heat increase for our designated point (xIDHist, yIDHist), explaining the different lines coming from our initial starting temperatures in each plot. 

## Question 3:

![Means for Static](fig/means0.png)
![Maxes for Static](fig/maxs0.png) \
Above are our histogram plots for the static simulation suite. Note that, for all three scheduling types, these histograms are identical. The histogram plots for the other scheduling types are in writeup/fig/. To interpret these results, we can recall that a histogram makes "bins", which are typically defined as a domain centered around a number value, and then counts how many times number values in that domain are seen in the files presented, then plots a rectangle centered at the number value, that has a height corresponding to the count of that value and a width corresponding to the values that are sorted into the bin. 

Now that we understand how to interpret the histograms, we can verify that they do match our expections for each case. Recall that we are running $36$ simulations, from the fact that our simulations cycled through combinations of 4 source temperatures, 3 boundary values, and 3 source locations. Recall as well that all simulations output three distinct temperature distributions as seen above in the time series plots.

For the histogram of the means, as seen in our time series plots, we see a three distinct groupings around $1, 5,$ and $10$.  Also note that each of these means occurs 12 times. From our time series plots, if we were to eyeball these means, they would fall around $1, 5,$ and $10$. Thus, we see a total of $36$ means that are around the values we see in the time series plots. Note as well that each boundary value is around the values of these means, which makes intuitive sense as the heat diffuses across the material, making the cells increase in temperature, but not drastically changing their overall values. Since there are 12 simulations initialized for each of these boundary values, we should expected 12 simulations to have means around those boundary values.  Thus, our means behave as expected, since they match our time series plots and our understanding of the suites' initial conditions.  

For the histogram of the maxes, as discussed above in our unit test, we expect the maxes of each simulation to be equivalent to the initalized source temperature of that simulation. Recall that we define our initalized source temperature to be between $10$ and $100$ and be evenly space. Therefore, we can expect to see our bins containing the values $10, 40, 70$ and $100$. Recall as well that we ran $36$ simulations, and thus expect each of these maxes to occur 9 times, based off how our suites run. Upon review of the histogram for the static scheduling, we see that all of our expectations hold. There are found distinct bins containing our source temperatures, and all have a height of $9$. 

## Question 4:

![Weak Scaling Time Plot](fig/scalability.png)

We can interpret these results as the amount of time it takes to run our heat simulation (time depicted on the $y$-axis) on a certain number of threads (number of threads depicted on the $x$-axis). Each point on the line shows an exact evaluation we conducted, witha  general line of fit between each point drawn as well. The different lines show the results for different scheduling types, with blue being dynamic, orange static, and green guided.

Looking at our weak scalability testing times, each scheduling time takes approximately $6$ seconds to complete with one thread.  With 2 threads, each took
approximately $3.9$ seconds on average. For $4$ threads it took approximately $3$ seconds on average. For $8$ threads it took approximately $2.6$ seconds
on average. For $16$ threads it took approximately $2.4$ seconds on average. Finally, for $32$ threads it took approximately $2.3$ seconds on
average. 

These results make intuitive sense, as the more threads we have the less time it should theoretically take to complete our heat simulation. We can see however, that there is a significant decrease in time between $1$ and $2$ threads and $2$ and $4$ threads, but a marginally less significant decrease in time between $4$ through $32$ threads. This suggests that the increase in resources to run the simulatiosn with more than 4 threads might not be outweighed by the time it takes toi achieve results of the simulation. 

![Weak Scaling Efficiency Plot](fig/efficiency.png)

We can interpret these results as the efficiency of our heat simulation (time depicted on the $y$-axis) on a certain number of threads (number of threads depicted on the $x$-axis). Each point on the line shows an exact evaluation we conducted, witha  general line of fit between each point drawn as well. The different lines show the results for different scheduling types, with blue being dynamic, orange static, and green guided. 


We follow a systematic and intutive approch to calculating efficiency. We use a thread count of 1 as a baseline time, and to find the efficiency, we use the following equation: 

$$ \text{efficiency} = \frac{\text{baseline time}}{\text{(number of threads)(time simulation took with number of threads)}}. $$

One can interpret this equation as follows. Let's start with an example. If my simulation took one second to run on one thread, and half a second to run on two threads, we would measure the efficiency as one using the equation above. In other terms, the simulation was equally split between the two threads, and my time of simulation decreased by $\frac{1}{\text{number of threads}}$. One can imagine that, if on two threads, the simulation took less than half a second, our efficiency would be greater than one, and if the simulation took more than half a second, the efficiency would be less than one. Obviously, an efficiency of one is an ideal case, and not one we always see in practice. We can make more general trends though. If our simulation with a certain number of threads has an efficiency close to one, we can state that might be worth running. If our efficiency is closer to zero, we can state that it might not be worth running.

So, for interpreting our results, we see that there exists downward trend with our graph. This tells us that our threadsare becoming less efficient the more we add, since as we increase the number of threads, our efficiency trends towards zero rather quickly. One can also note that static scheduling outperforms guided and dynamic in terms of efficiency, which we will discuss in the next question.

## Question 5:

After looking at our smaller scale results in timing and efficiency (1-8 threads), we do notice some slight differences between the trends of scheduling schemes. In our Scheduling Type vs. Timing plot, we notice that the static scheduling type took a bit longer (approximately 6.2 seconds) than the dynamic and guided scheduling types (approximately 5.85 seconds). When we drop down to two threads, we do notice that our static timing drops, and is very similar to our guided timing, (approximately 3.8 seconds). Our dynamic timing took a hit and was a bit slower than the static and guided timings, (approximately 4 seconds). This trend continues for our 4 and 8 threads. At 4 threads, dynamic is once again the slowest at approximately 3 seconds where static and guided were very close to each other at approximately 2.9 seconds. For 8 threads our dynamic timing was the slowest at approximately 2.65 seconds, where static and guided took approximately 2.55 seconds. Overall, we see static was the slowest with one thread, but dynamic was the slowest with 2, 4, and 8 threads. 

What might explain this increased timing in dynamic scheduling is the cost of continuously assigning small chunks of memory for the threads to work on. If our simulation size is small, then most of the memory can be fit on the L1 and L2 cache. This means there will not be a lot of memory misses. When this is the case, dynamic scheduling may struggle as it is having to spend time on continuously assigning new memory to the threads and is not facing the benefits of reducing the cache misses as there are not a lot of misses in the first place. We believe static being the slowest at 1 thread is just random noise as there should not really be much difference between the 3 scheduling types due to memory being allocated the same for just 1 thread.

In our Scheduling Type vs. EFficency plot, we notice that for one thread all scheduling types has an efficiency of 1, which makes sense as we are comparing our thread efficiency to our base case of one thread. For 2 threads, we notice that static has the highest efficiency, guided is in the middle, and dyanmic has the lowest efficiency. This trend continues when there are 4 and 8 threads, though dynamic seems to be catching up inefficiency to guided very slowly. Static is unwavering at the top for being most efficient. 

Once again, this relates to our L1 and L2 cache, and the amount of cache misses. Dynamic is the slowest as having to continuously allocate new memory for its threads. We believe the efficiency for dynamic catching up to the efficiency of guided is due to dyanamic scheduling giving each thread more work when the thread is done. This causes less waiting for work for dynamic shceduling compared to static or guided scheduling. We believe static scheduling would have a very equal efficiency to guided, but due to our static scheduling having the slightly higher time with just one thread (random noise), this caused our efficiency to be slightly higher for all threads for static.


## Question 6:

When we are working with 16-32 threads, we are using a more of the node, since we are running with more cores. Wendian has 32 cores per node, so for 16 threads we use half the node and at 32 threads we use a full node. Note that each core is doing a smaller amount of work, which generally takes less time to do the alloted work. However, there are at least twice as many messages containing data and information being sent by the increase in cores, which makes the amount of time won by using more threads less noticeable. This description tracks with the trends we see in our graphs. 

Note that at 16-32 cores, the amount of time it takes for the simulation to run is ~$0.08$ seconds faster. To a human, this is negligible. Our efficiency is a closer to $0$ for 32 cores than for $16$ cores, implying that $32$ cores is less efficent than $16$. 

Note the trends discussed above for the Scheduling Type vs. Time. At 16 all three scheduling schemes are very similar, in fact more similar than they are for any other thread count. At 32 threads, state is slightly faster than the other two, but they are all generally in the same place. This trends slightly different than before, where dynamic was always slower than the other two schemes. We see that dynamic performs the most similarly to the other two at 32 threads. We believe this is due to the fact that there are more processors, so there is less lag time between work being requested and cores being avaliable. Static outperforms the other two schemes at 16 and 32 threads. We believe this has to do with the fact that number of iterations is even, so there is no processing the distribution of any extra iterations that are not caught by the standard even distribution. 

Now, note the trends discussed above for the Scheduling Type vs. Efficency plot. We see that the general trends still hold for 16 and 32 threads and that static outperforms the other two schemes. However, we see dynamic and guided become one in the same. We believe this again has to do with lag time between work requested and cores avaliable, as mentioned above. The amount of time it takes to run is directly associated to the efficency, so the trends and rational described above hold true for efficiency as well. 

## Question 7:
We do not believe our code has bugs, as all our results are as expected.
