#include <stdio.h>
#include <string.h>

#include "line.c"
#include "renderer.c"
#include "termios.c"

block *read_file(char *filename) {
	FILE *file = fopen(filename, "r");
	char *buffer = malloc(BLOCK_SIZE);

	block *result = block__new();
	block *last_block = result;
	
	while(fread(buffer, 1, INIT_BLOCK_SIZE, file) > 0) {
		last_block->next = block__new();
		last_block = last_block->next;
		memcpy(last_block->buffer, buffer, INIT_BLOCK_SIZE);
	}

	fclose(file);
	free(buffer);

	return block__remove(result);
}

void loop(block *file) {
	size_t row_no = 0;
	size_t col_no = 0;
	char input[4096] = {0};

	while(1) {
		ssize_t bytes_read = read(STDIN_FILENO, input, sizeof(input));

		if(bytes_read <= 0) {
			break;
		}

		switch(input[0]) {
			case '\n':
				row_no += 1;
				col_no = 0;
				break;
			default:
				col_no += 1;
				break;
		}
	}
}

int main(int argc, char **argv) {
	if(argc <= 1) {
		puts("Needs a file to edit");
		return -1;
	}

	block *file = read_file(argv[1]);
	
	renderer__clear_screen();
	// enable_raw_mode();
	loop(file);
	// disable_raw_mode();

	block__free(file);
	return 0;
}

