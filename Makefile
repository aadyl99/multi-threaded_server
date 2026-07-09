CC = gcc

all:
	$(CC) src/main.c src/server.c -o server -lws2_32

run:
	server.exe