unitTest:
	mpicc test/unitTestGaussSeidel.c code/gaussSeidelPUtils.c code/vectorP.c code/gaussSeidel.c code/vector.c code/laplacian.c -o obj/unitTestGaussSeidel -lm
	./obj/unitTestGaussSeidel

integrationTest:
	mpicc test/integrationTestGaussSeidel.c code/gaussSeidelPUtils.c code/vectorP.c code/gaussSeidel.c code/vector.c code/laplacian.c -o obj/integrationTestGaussSeidel -lm
	mpirun -np 2 ./obj/integrationTestGaussSeidel 50
	
gaussSeidelP: 
	mpicc -o obj/gaussSeidelP code/gaussSeidelP.c code/vectorP.c code/gaussSeidelPUtils.c code/laplacian.c -lm


runGaussSeidelP:
	mpirun -np 4 ./obj/gaussSeidelP 8 1.0 

plotError:
	python test/plotError.py

clean:
	rm -f obj/gaussSeidelP
	rm -f obj/unitTest*
	rm -f obj/visGSP
	rm -f obj/integrationTestGaussSeidel
	rm -f results/error.txt
	rm -f vis/change_over_iterations.txt


visGSP:
	mpicc -o obj/visGSP vis/visGSP.c code/vectorP.c code/gaussSeidelPUtils.c code/laplacian.c -lm	


runVisGSP:
	mpirun -np 4 ./obj/visGSP 8 1.0
	cd vis
	sbatch vis/matlabSubmit.sh

