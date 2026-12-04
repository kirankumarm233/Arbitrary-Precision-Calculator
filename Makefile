APC.out: main.c helper.c addition.c subtraction.c multiplication.c division.c apc.h
	gcc main.c helper.c addition.c subtraction.c multiplication.c division.c -o APC.out

clean:
	rm -f APC.out