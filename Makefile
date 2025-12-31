all: main.c
	gcc -g main.c -o bfi

clean:
	rm -f bfi
