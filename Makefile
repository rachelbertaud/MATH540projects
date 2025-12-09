unitTest:
	gcc test/unitTestGaussSeidel.c code/gaussSeidel.c code/vector.c code/laplacian.c -o obj/unitTestGaussSeidel -lm
	./obj/unitTestGaussSeidel

clean:
	rm -f obj/unitTest* 
