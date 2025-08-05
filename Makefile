CC = gcc
SRC = src/main.c
FLAGS = -c -Wall
WIN_EXECUTABLE = bin/db.exe

win: ${WIN_EXECUTABLE}

${WIN_EXECUTABLE}: main.o
	${CC} main.o -o ${WIN_EXECUTABLE}

main.o: ${SRC}
	${CC} ${FLAGS} ${SRC}

win_clean:
	del main.o, "bin\\db.exe"