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
a 1 (like a boolean). We then test to see if in any instances if all these values are 1, then we have a deuplicate.
The expected outcome of this test would be to have no print error statements and for our function to return a flag of 
value 0. If there was an error we would have a print statement that told us so, and also a flag return value of greater than 0.

test 3//

test 4//


Question 2: // 



Question 3:



Question 4:


Question 5:


Question 6:


Question 7:

