#ifndef RENDERER__DEFS
#define RENDERER__DEFS

#include <unistd.h>
#include <string.h>

#include "types.h"
#include "line.c"

#define RESET_POSITION_SEQUENCE "\033[1;1H"

#define RENDERER__NEWLINE "\r\n"
#define RENDERER__BACKSPACE "\033[D \033[D"

/// NOTE: Only runs on Unix based operating systems
/// Prints a string to the screen without a newline
static inline void renderer__print(char *string) {
	write(STDOUT_FILENO, string, strlen(string));
}

/// NOTE: Only runs on Unix based operating systems
// Prints a string to the sccreen with a newline
// FOr portability reasons, puts() is recommended over this function
static inline void renderer__println(char *string) {
	write(STDOUT_FILENO, string, strlen(string));
	write(STDOUT_FILENO, "\n", 1);
}

/// Clears the screen, like you might expect
void renderer__clear_screen() {
	renderer__print("\033[0m\033[0;0H\033[2J\033[3J");
}

void renderer__page(block *file, usize start, usize no_lines) {
	renderer__clear_screen();

	no_lines = no_lines + start;
	line current_line;

	for(usize i = start; i < no_lines; i++) {
		current_line = line__get(file, i);

		if(current_line.start == NULL || current_line.end == NULL) {
			return;
		}
		
		line__print(current_line);
	}
}

#endif
