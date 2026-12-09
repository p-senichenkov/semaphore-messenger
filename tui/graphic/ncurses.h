#if __has_include(<ncursesw/curses.h>)
#include <ncursesw/curses.h>
#elif __has_include(<ncursesw/ncurses.h>)
#include <ncursesw/ncurses.h>
#elif __has_include(<ncursesw.h>)
#include <ncursesw.h>
#elif __has_include(<cursesw.h>)
#include <cursesw.h>
#else
#include <curses.h>
#endif
