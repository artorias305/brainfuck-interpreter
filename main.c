#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define TOTAL_BYTES 30000

typedef uint8_t u8;

void view_memory(u8 *mem, int limit)
{
	printf("memory blocks\n");
	printf("-------------\n");
	for (int i = 0; i < limit; i++) {
		printf("[%d]", mem[i]);
	}
	printf("\n");
}

int main(int argc, char **argv)
{
	if (argc < 2) {
		fprintf(stderr, "Usage: %s <brainfuck file>\n", argv[0]);
		return 1;
	}

	FILE *fp = fopen(argv[1], "r");
	if (!fp) {
		perror("fopen");
		return 1;
	}

	int ch;

	u8 *base = (u8 *)calloc(TOTAL_BYTES, sizeof(u8));
	if (!base) {
		perror("calloc");
		fclose(fp);
		return 1;
	}

	u8 *mem = base;

	// view_memory(base, 20);

	int c;

	while ((ch = fgetc(fp)) != EOF) {
		switch (ch) {
		case '>':
			if (mem < base + TOTAL_BYTES - 1)
				mem++;
			break;
		case '<':
			if (mem > base)
				mem--;
			break;
		case '+':
			(*mem)++;
			break;
		case '-':
			(*mem)--;
			break;
		case '[':
			if (*mem == 0) {
				int depth = 1;
				while (depth > 0) {
					ch = fgetc(fp);
					if (ch == EOF)
						break;
					if (ch == '[')
						depth++;
					else if (ch == ']')
						depth--;
				}
			}
			break;
		case ']':
			if (*mem != 0) {
				int depth = 1;
				long pos;
				while (depth > 0) {
					pos = ftell(fp);
					fseek(fp, -2, SEEK_CUR);
					ch = fgetc(fp);

					if (ch == '[')
						depth--;
					else if (ch == ']')
						depth++;
				}
			}
			break;
		case ',':
			c = getchar();
			*mem = (c == EOF) ? 0 : (u8)c;
			break;
		case '.':
			putchar(*mem);
			break;
		default:
			break;
		}
	}

	// view_memory(base, 20);

	free(base);
	fclose(fp);
	return 0;
}
