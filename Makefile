unitTest:
	gcc test/unitTestGaussSeidel.c code/gaussSeidel.c code/vector.c code/laplacian.c -o obj/unitTestGaussSeidel -lm
	./obj/unitTestGaussSeidel

gaussSeidel: 
	mpicc -o obj/gaussSeidel code/gaussSeidelP.c code/laplacian.c code/vectorP.c -lm

M = 50
# gaussSeidel obj structure referenced in lab 04
runGSP: obj/gaussSeidel
	mpirun -np 2 ./obj/gaussSeidel ${M}
#runGSP referenced from lab 04	

tests:
	make runGSP

gaussSeidelP: 
	mpicc -o gaussSeidelP code/gaussSeidelP.c code/vectorP.c -lm

runGaussSeidelP:
	mpirun -np 4 ./gaussSeidelP 8 1.0

clean:
	rm -f obj/unitTest* 
	rm obj/gaussSeidel
