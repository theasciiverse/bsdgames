/* Asciiverse: what the games need from POSIX that MinGW's C library
 * lacks, for the Windows build (asciiverse/build.sh under MSYS2). Included
 * before every file there (-include); not used on Linux or macOS. */
#pragma once
#ifdef _WIN32
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <io.h>
#include <direct.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <signal.h>
#include <unistd.h>
#include <time.h>

/* curses is PDCurses with wide characters (PDC_WIDE) and UTF-8 */
#define NCURSES_WIDECHAR 1

/* Unix signals Windows does not raise: distinct numbers below 32, which
 * signal() refuses, so their handlers are simply not installed */
#ifndef SIGHUP
#define SIGHUP  1
#endif
#ifndef SIGQUIT
#define SIGQUIT 3
#endif
#ifndef SIGBUS
#define SIGBUS  10
#endif
#ifndef SIGSYS
#define SIGSYS  12
#endif
#ifndef SIGTSTP
#define SIGTSTP 18
#endif
#define psignal(sig, s) fprintf (stderr, "%s: signal %d\n", (s), (sig))

/* mkdir has no mode on Windows */
#define mkdir(p, m) _mkdir (p)
#ifndef S_IRWXU
#define S_IRWXU (_S_IREAD | _S_IWRITE | _S_IEXEC)
#endif
#ifndef S_IRUSR
#define S_IRUSR _S_IREAD
#endif
#ifndef S_IWUSR
#define S_IWUSR _S_IWRITE
#endif

/* scattered reads and writes, and file locks (one player at a time) */
struct iovec { void* iov_base; size_t iov_len; };
ssize_t readv (int fd, const struct iovec* iov, int n);
ssize_t writev (int fd, const struct iovec* iov, int n);
#define LOCK_SH 1
#define LOCK_EX 2
#define LOCK_NB 4
#define LOCK_UN 8
int flock (int fd, int op);

/* the player's name; no parent process id to seed with */
char* getlogin (void);
int av_gethostname (char* name, int len);
#define gethostname av_gethostname
#define getppid() 0
unsigned int av_sleep (unsigned int s);
#define sleep av_sleep
/* wall-clock time without winpthreads */
int av_clock_gettime (int clk, struct timespec* ts);
#undef clock_gettime
#define clock_gettime av_clock_gettime

/* gomoku's byte order */
#ifndef BYTE_ORDER
#define LITTLE_ENDIAN 1234
#define BIG_ENDIAN 4321
#define BYTE_ORDER LITTLE_ENDIAN
#endif

/* PDCurses reports a resized console as KEY_RESIZE but updates LINES and
 * COLS only when told, with resize_term(0, 0); ncurses does it itself, and
 * the games redraw for their new size on KEY_RESIZE as on Unix */
#include <curses.h>
int av_wgetch (WINDOW* w);
#define wgetch(w) av_wgetch (w)
#undef getch
#define getch() av_wgetch (stdscr)
#endif
