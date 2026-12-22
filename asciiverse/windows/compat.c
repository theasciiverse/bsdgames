/* Asciiverse: the functions compat.h declares, for the Windows build. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "compat.h"

/* Files open in binary mode, as on Unix: the score files and saved games
 * are binary, and text mode would turn their 0x0A bytes into CR LF. */
__attribute__((constructor)) static void av_binary_files (void)
{
    _fmode = _O_BINARY;
    _setmode (_fileno (stdin), _O_BINARY);
}

ssize_t readv (int fd, const struct iovec* iov, int n)
{
    ssize_t total = 0;
    for (int i = 0; i < n; ++i) {
	int r = _read (fd, iov[i].iov_base, (unsigned) iov[i].iov_len);
	if (r < 0)
	    return total ? total : -1;
	total += r;
	if ((size_t) r < iov[i].iov_len)
	    break;
    }
    return total;
}

ssize_t writev (int fd, const struct iovec* iov, int n)
{
    ssize_t total = 0;
    for (int i = 0; i < n; ++i) {
	int r = _write (fd, iov[i].iov_base, (unsigned) iov[i].iov_len);
	if (r < 0)
	    return total ? total : -1;
	total += r;
    }
    return total;
}

int flock (int fd, int op)
{
    HANDLE h = (HANDLE) _get_osfhandle (fd);
    OVERLAPPED ov = {0};
    if (h == INVALID_HANDLE_VALUE)
	return -1;
    if (op & LOCK_UN)
	return UnlockFileEx (h, 0, MAXDWORD, MAXDWORD, &ov) ? 0 : -1;
    DWORD f = (op & LOCK_EX) ? LOCKFILE_EXCLUSIVE_LOCK : 0;
    if (op & LOCK_NB)
	f |= LOCKFILE_FAIL_IMMEDIATELY;
    return LockFileEx (h, f, 0, MAXDWORD, MAXDWORD, &ov) ? 0 : -1;
}

char* getlogin (void)
{
    return getenv ("USERNAME");
}

unsigned int av_sleep (unsigned int s)
{
    Sleep (s * 1000);
    return 0;
}

int av_gethostname (char* name, int len)
{
    const char* c = getenv ("COMPUTERNAME");
    snprintf (name, len, "%s", c ? c : "localhost");
    return 0;
}

int av_clock_gettime (int clk, struct timespec* ts)
{
    (void) clk;
    FILETIME ft;
    GetSystemTimePreciseAsFileTime (&ft);
    unsigned long long t = ((unsigned long long) ft.dwHighDateTime << 32) | ft.dwLowDateTime;
    t -= 116444736000000000ULL;	/* 1601 to 1970, in 100 ns */
    ts->tv_sec = (time_t) (t / 10000000ULL);
    ts->tv_nsec = (long) (t % 10000000ULL) * 100;
    return 0;
}

#undef wgetch
int av_wgetch (WINDOW* w)
{
    int k = wgetch (w);
    if (k == KEY_RESIZE)
	resize_term (0, 0);
    return k;
}
