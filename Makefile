# make: main.c users.c strlib.c
# 	gcc -o main.c users.c strlib.c

CC=gcc
CFLAGS=-I.
.SILENT:
make: main.c users.c strlib.c
	$(CC) -o banksystem main.c users.c strlib.c files.c
	./banksystem
