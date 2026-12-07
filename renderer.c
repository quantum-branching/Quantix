#include <unistd.h>
#include <string.h>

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
