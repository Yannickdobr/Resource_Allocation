# Makefile.mak

CC = gcc
CFLAGS = -m32 
LDFLAGS = -m32 -L"../lib" -lGL -lGLU -lglut -lm 
EXEC = ../bin/Allocation_Rsrc.exe  
	
all : $(EXEC)
	$(EXEC)

$(EXEC): Initialisation.o Simulation.o Allocation_strategy.o  Main.o  Utilities.o
	$(CC) -o $(EXEC) $^ $(LDFLAGS)

Main.o: ../src/Main.c
	$(CC) -c $< $(CFLAGS)

Initialisation.o: ../src/function/Initialisation.c
	$(CC) -c $< $(CFLAGS)

Simulation.o: ../src/function/Simulation.c
	$(CC) -c $< $(CFLAGS)

Allocation_strategy.o: ../src/function/Allocation_strategy.c
	$(CC) -c $< $(CFLAGS)

Utilities.o: ../src/function/Utilities.c
	$(CC) -c $< $(CFLAGS)

clean:
	rm *.o