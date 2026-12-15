make:
	gcc -Wall -Wextra client.c -o client
	gcc -Wall -Wextra server.c -o server

memcheck:
	valgrind --leak-check=full --show-leak-kinds=all ./client ./server

clean:
	rm -f client
	rm -f server
