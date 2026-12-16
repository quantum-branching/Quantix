#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "input.h"
#include "types.h"

#include "line.c"
#include "renderer.c"
#include "termios.c"

#define PAGE_LENGTH 75

usize col_no = 0;
usize row_no = 0;

void refresh_page(block *file) {
	char hello[6] = "hello"; //TODO: Change this to get the new buffer
	line__set(file, line__get(file, row_no), (line) {hello, hello + 5});
	
	renderer__page(file, row_no, PAGE_LENGTH);
	renderer__print(RESET_POSITION_SEQUENCE);
}

void change_row(int row, char *print) {
	if(row < 0 || row > PAGE_LENGTH) {
		return;
	}

	row_no = row;

	if(print) {
		renderer__print(print);
	}
}

/// Returns whether or not strings a and b have equal contents
static inline int streq(char *a, char *b) {
	return !strcmp(a, b);
}

block *read_file(char *filename) {
	if(filename == NULL) {
		return NULL;
	}
	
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
	if(file == NULL) {
		return;
	}
	
	char input[4096] = {0};

	col_no = 0;
	row_no = 0;
	
	renderer__page(file, 0, PAGE_LENGTH);
	// Sets the cursor to (0,0)
	renderer__print(RESET_POSITION_SEQUENCE);

	while(1) {
		isize bytes_read = read(STDIN_FILENO, input, sizeof(input));
		
		if(bytes_read <= 0) {
			break;
		}

		input[bytes_read] = '\0';

		switch(input[0]) {
			case INPUT__ESCAPE_KEY:
				if(streq(input, INPUT__UP)){
					change_row(row_no - 1, INPUT__UP);
					break;
				}
				
				if(streq(input,  INPUT__DOWN)){
					change_row(row_no + 1, INPUT__DOWN);
					break;
				}

				if(streq(input, INPUT__RIGHT)) {
					col_no += 1;
					renderer__print(INPUT__RIGHT);
					break;
				}

				if(streq(input, INPUT__LEFT)) {
					col_no -= 1;
					renderer__print(INPUT__LEFT);
					break;
				}

				// This maps to the escape key - exits the editor
				if(!input[1]) {
					renderer__clear_screen();
					return;
				}

				break;
			case '\r':
			case '\n':
				change_row(row_no + 1, "\r\n");
				col_no = 0;
				break;
			case INPUT__BACKSPACE:
				renderer__print(RENDERER__BACKSPACE);
				col_no -= 1;
				break;
			default:
				write(STDOUT_FILENO, input, 1);
				row_no += 1;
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

