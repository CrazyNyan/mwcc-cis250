build:
	gcc -Wall -Wextra inventory.c -o inventory

debug:
	gcc -g inventory.c -o inventory

memcheck:
	valgrind --leak-check=full --show-leak-kinds=all ./inventory

clean:
	rm -f inventory
