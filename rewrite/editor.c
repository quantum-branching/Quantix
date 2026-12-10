#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "input.h"
#include "types.h"

#include "line.c"
#include "renderer.c"
#include "termios.c"

#define PAGE_LENGTH 75

/// Returns whether or not strings a and b have equal contents
static inline int streq(char *a, char *b) {
	return !strcmp(a, b);
}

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
	usize row_no = 0;
	usize col_no = 0;
	char input[4096] = {0};

	renderer__page(file, 0, PAGE_LENGTH);
	// Sets the cursor to (0,0)
	renderer__print(RESET_POSITION_SEQUENCE);

	while(1) {
		isize bytes_read = read(STDIN_FILENO, input, sizeof(input));
		input[bytes_read] = '\0';

		if(bytes_read <= 0) {
			break;
		}

		switch(input[0]) {
			case INPUT__ESCAPE_KEY:
				if(streq(input, INPUT__UP)){
					if(col_no <= 0) {
						break;
					}
					
					col_no -= 1;
					renderer__print(INPUT__UP);
					break;
				}
				
				if(streq(input,  INPUT__DOWN)){
					if(col_no >= PAGE_LENGTH) {
						break;
					}

					col_no += 1;
					renderer__print(INPUT__DOWN);
					break;
				}

				if(streq(input, INPUT__RIGHT)) {
					row_no += 1;
					renderer__print(INPUT__RIGHT);
					break;
				}

				if(streq(input, INPUT__LEFT)) {
					row_no -= 1;
					renderer__print(INPUT__LEFT);
					break;
				}

				// This maps to the escape key - exits the editor
				if(!input[1]) {
					renderer__clear_screen();
					return;
				}

				break;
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
	enable_raw_mode();
	loop(file);
	disable_raw_mode();

	block__free(file);
	return 0;
}

