test:
	gcc test/unitTestGaussSeidel.c code/vector.c -o obj/unitTestGaussSeidel -lm
	./obj/unitTestGaussSeidel
	
clean:
	rm -f obj/unitTest* 