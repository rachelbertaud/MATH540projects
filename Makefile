unitTest:
	mpicc test/unitTestGaussSeidel.c code/gaussSeidelPUtils.c code/vectorP.c code/gaussSeidel.c code/vector.c code/laplacian.c -o obj/unitTestGaussSeidel -lm
	./obj/unitTestGaussSeidel

tests:
	
gaussSeidelP: 
	mpicc -o obj/gaussSeidelP code/gaussSeidelP.c code/vectorP.c code/gaussSeidelPUtils.c code/laplacian.c -lm

runGaussSeidelP:
	mpirun -np 4 ./obj/gaussSeidelP 8 1.0

clean:
	rm -f obj/unitTest* 
	rm obj/gaussSeidelP
	
resultsClean: 
	rm results/error.txt
