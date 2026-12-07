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
	line current_line = line__get(file, 0);
	line__print(current_line);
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

