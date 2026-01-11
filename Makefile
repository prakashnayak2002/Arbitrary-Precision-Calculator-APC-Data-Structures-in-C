SRC := $(wildcard *.c)
OBJ := $(patsubst %.c , %.o , $(SRC))
cal.out : $(OBJ)
	gcc -o $@ $^
clean :
	rm  *.out *.o
