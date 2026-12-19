#ifndef LINE__DEFS
#define LINE__DEFS

#include <string.h>
#include <unistd.h>

#include "block.c"
#include "types.h"

#define LINE__NULL (line) {NULL, NULL}

#define LINE__IS_NULL(line) (!(line).start || !(line).end)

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

		if(buffer == NULL) {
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

void line__set(block *buffer, line original, line new) {
	if(buffer == NULL || LINE__IS_NULL(original) || LINE__IS_NULL(new)) {
		return;
	}

	while(buffer->buffer > original.start || (buffer->buffer + BLOCK_SIZE) <= original.start) {
		buffer = buffer->next;

		if(buffer->next == 0) {
			return;
		}
	}

	usize length = new.end - new.start;
	usize buffer_left = strnlen(original.end + 1, buffer->buffer + BLOCK_SIZE - (original.end + 1));

	strncpy(original.start + length + 1, original.start, buffer_left);
	strncpy(original.start, new.start, length);

	strncpy(original.start + length, "\n", 1);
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
