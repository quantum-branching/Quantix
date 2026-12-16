#ifndef LINE__DEFS
#define LINE__DEFS

#include <string.h>
#include <unistd.h>

#include "block.c"

#define LINE__NULL (line) {NULL, NULL}

typedef struct {
  char *start;
  char *end;
} line;

line line__get(block *buffer, int line_no) {
	if(buffer == NULL || line_no < 0) {
		return LINE__NULL;
	}
	
	char *init_buffer = buffer->buffer;
	char *buffer1 = init_buffer;

	for(int i = 0; i < line_no; i++) {
		buffer1 = strchr(buffer1, '\n') + 1;

		if(buffer == 0) {
			return LINE__NULL;
		}

		if(buffer1 > init_buffer + BLOCK_SIZE) {
			buffer = buffer->next;
			init_buffer = buffer->buffer;
			buffer1 = init_buffer;
		}
	}

	return (line) {buffer1, strchr(buffer1, '\n')};
}

void line__print(line self) {
	if(!self.start) {
		return;
	}
	
	write(STDOUT_FILENO, self.start, self.end - self.start);
	write(STDOUT_FILENO, "\r\n", 2);
}

/// Writes the line over the old line
void line__refresh(line self) {
	if(!self.start) {
		return;
	}

	write(STDOUT_FILENO, "\r", 1);
	write(STDOUT_FILENO, self.start, self.end - self.start);
}

#endif
