allTest: 
	sbatch test/test.sh

unitTest:
	mpicc test/unitTestGaussSeidel.c code/gaussSeidelPUtils.c code/vectorP.c code/gaussSeidel.c code/vector.c code/laplacian.c -o obj/unitTestGaussSeidel -lm
	./obj/unitTestGaussSeidel

integrationTest:
	mpicc test/integrationTestGaussSeidel.c code/gaussSeidelPUtils.c code/vectorP.c code/gaussSeidel.c code/vector.c code/laplacian.c -o obj/integrationTestGaussSeidel -lm
	mpirun -np 2 ./obj/integrationTestGaussSeidel 50 #<max_iters>
	
gaussSeidelP: 
	mpicc -o obj/gaussSeidelP code/gaussSeidelP.c code/vectorP.c code/gaussSeidelPUtils.c code/laplacian.c -lm

runGaussSeidelP:
	mpirun -np 4 ./obj/gaussSeidelP 16 1.0 

plotError:
	python scriptsForVisualization/plotError.py 

visGSP:
	mpicc -o obj/visGSP scriptsForVisualization/visGSP.c code/vectorP.c code/gaussSeidelPUtils.c code/laplacian.c -lm	

runVisGSP:
	mpirun -np 4 ./obj/visGSP 8 1.0
	sbatch scriptsForVisualization/matlabSubmit.sh

clean:
	rm -f obj/gaussSeidelP
	rm -f obj/unitTest*
	rm -f obj/visGSP
	rm -f obj/integrationTestGaussSeidel
	rm -f results/*.txt
	
