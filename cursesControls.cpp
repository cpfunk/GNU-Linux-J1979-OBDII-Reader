#include "cursesControls.h"
#include <ncurses.h>
#include <unistd.h>
#include <sys/ioctl.h>

typedef struct {
	int x;
	int y;
} dimension;

void cursesControls::start_curses()
{
  struct winsize terminalSize;
	
	//get terminal window dimensions
	ioctl(STDOUT_FILENO, TIOCGWINSZ, &terminalSize);
	
	//if terminal window is larger than default then scale ncurses window to fit terminal
	if (winSize.y < terminalSize.ws_row) {
		winSize.y = terminalSize.ws_row;
	}
	if (winSize.x < terminalSize.ws_col) {
		winSize.x = terminalSize.ws_col;
	}
  //start curses mode
	initscr();
	//enable ^C exit
	cbreak();
	//hide keyboard input
	//noecho();
	//make curser invisible
	//curs_set(0);
	
	//create ncurses window
	WINDOW *winMain = newwin(80, 80, 0, 0);

  mvwprintw(winMain, 2, 2, "HELLO WORLD!", 12);

	wrefresh(winMain);
}

void cursesControls::add_list(cursesList);

void cursesControls::end_curses()
{
  endwin();
}