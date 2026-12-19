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

char *line_buffer = NULL;

void refresh_page(block *file) {
	char *end = strchr(line_buffer, '\n');

	if(end == NULL) {
		end = strlen(line_buffer) + line_buffer;
	}

	if(end == NULL) {
		return;
	}
	
	// line__set(file, line__get(file, row_no), (line) {line_buffer, end});
	
	renderer__page(file, row_no, PAGE_LENGTH);
	renderer__print(RESET_POSITION_SEQUENCE);
	
	// renderer__clear_screen();
	// line__print((line) {line_buffer, end});
}

void change_col(int column, char *print) {
	if(column < 0) {
		return;
	}

	col_no = column;

	if(print) {
		renderer__print(print);
	}
}

void change_row(block *file, int row, char *print) {
	if(row < 0) {
		return;
	}

	row_no = row;

	if(print) {
		renderer__print(print);
	}

	line ln = line__get(file, row_no);

	strncpy(line_buffer, ln.start, ln.end - ln.start);
	line_buffer[ln.end - ln.start] = '\0';

	// renderer__print(file->buffer);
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
	char ln_bfr[4096] = {0};

	line_buffer = ln_bfr;

	col_no = 0;
	row_no = 0;

	change_row(file, 0, "");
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
					refresh_page(file);
					change_row(file, row_no - 1, INPUT__UP);
					break;
				}
				
				if(streq(input,  INPUT__DOWN)){
					refresh_page(file);
					change_row(file, row_no + 1, INPUT__DOWN);
					break;
				}

				if(streq(input, INPUT__RIGHT)) {
					change_col(col_no + 1, INPUT__RIGHT);
					break;
				}

				if(streq(input, INPUT__LEFT)) {
					change_col(col_no - 1, INPUT__LEFT);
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
				refresh_page(file);
				change_row(file, row_no + 1, "\r\n");
				col_no = 0;
				break;
			case INPUT__BACKSPACE:
				change_col(col_no - 1, RENDERER__BACKSPACE);
				break;
			default:
				write(STDOUT_FILENO, input, 1);
				line_buffer[col_no++] = input[0];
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

