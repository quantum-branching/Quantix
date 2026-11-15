#ifdef _WIN32
	#include "WindowsAPI.c"

	static inline int get_terminal_height() {
		CONSOLE_SCREEN_BUFFER_INFO csbi;
		HANDLE hStdout = GetStdHandle(STD_OUTPUT_HANDLE);

		if (hStdout == INVALID_HANDLE_VALUE) {
			return -1;
		}
	
		if (!GetConsoleScreenBufferInfo(hStdout, &csbi)) {
			return -1;
		}
		
		return csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
	}
#else
    	#include <sys/ioctl.h>
	#include "Termios.c"

	static inline int get_terminal_height() {
		struct winsize w;
		
		if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == -1) {
			perror("ioctl");
			return 1;
		}
		
		return w.ws_row;
	}
#endif