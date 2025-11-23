### __MAKEFILE___ ###

CC = gcc # variable CC contenant lcmd gcc
CFLAGS = -m32 # pour compiler sur du 32 bits
LDFLAGS = -m32 -L"../lib" -lopengl32 -lglut32 # importation des librairies
EXEC = ../bin/simulateur.exe # chemin d'acces au fichier exe

all : $(EXEC)
	$(EXEC)

$(EXEC): main.o fcfs.o rr.o sjf.o
	$(CC) -o $(EXEC) $^ $(LDFLAGS)

main.o: ../src/main.c
	$(CC) -c $< $(CFLAGS)

fcfs.o: ../src/algorithms/fcfs.c
	$(CC) -c $< $(CFLAGS)

rr.o: ../src/algorithms/rr.c
	$(CC) -c $< $(CFLAGS)

sjf.o: ../src/algorithms/sjf.c
	$(CC) -c $< $(CFLAGS)

clean:
	del *.o

mrproper: clean
	del -f $(EXEC)
