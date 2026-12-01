cheesy: main.c
	cc -lraylib -o cheesy main.c src/*.c

clean: 
	rm cheesy
