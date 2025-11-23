# ==============ADD YOUR RULES FOR YOUR UNIT TESTS HERE==================
# so that the clean rule below works, name your unit test executable(s) obj/unitTestSuite

oldTest:
	# build and run all provided unit tests
	gcc test/unitTestMat.c code/material.c -o obj/unitTestMat -lm
	./obj/unitTestMat
	gcc test/unitTestCheckPt.c code/material.c code/checkPt.c code/simulation.c -o obj/unitTestCheckPt -lm
	./obj/unitTestCheckPt
	gcc test/unitTestSim.c code/material.c code/checkPt.c code/simulation.c -o obj/unitTestSim -lm
	./obj/unitTestSim

newTest:
	# ****your commands (2 lines) here to build and run your new unit tests*****
	gcc test/unitTestSuite.c code/checkPt.c code/simulation.c code/material.c code/suite.c  -o obj/SuiteTest -lm -fopenmp
	./obj/SuiteTest

test:
	make oldTest
	make newTest

# =================END OF YOUR RULES FOR YOUR UNIT TESTS================


buildPointSim:
	gcc test/pointSim.c code/material.c code/checkPt.c code/simulation.c code/suite.c -o obj/pointSim -lm -fopenmp

# examples of how to run pointSim with 4 temp values and 3 boundary values for each scheduling mode
runPointSimStatic:
	./obj/pointSim 4 3 0

runPointSimDynamic:
	./obj/pointSim 4 3 1
	
runPointSimGuided:
	./obj/pointSim 4 3 2

# if you're having memory issues, you can use this to use valgrind (load proper modules first)
valTest:
	gcc -g test/pointSim.c code/material.c code/checkPt.c code/simulation.c code/suite.c -o obj/pointSim -lm -fopenmp
	valgrind ./obj/pointSim 4 3 0


# Run your visualization of output results that are a collection of time series at the same point under
# different initial conditions that all have 50 time steps. This is ok
# to run either on Wendian or on your personal computer. 

plotTimeSeries:
	python3 test/plotTimeSeries.py 0 50 
	python3 test/plotTimeSeries.py 1 50
	python3 test/plotTimeSeries.py 2 50

plotMaxMean:
	python test/plotMaxMean.py 0 
	python test/plotMaxMean.py 1 
	python test/plotMaxMean.py 2 

plotScalability:
	python3 test/plotScalability.py


clean:
	rm -f obj/unitTest* 
	rm -f obj/pointSim
	rm -f results/*.txt
	rm -f results/*.png
