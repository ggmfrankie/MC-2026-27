/* 
 * This file is licensed under the GNU General Public License version 3.
 * See the LICENSE file for details.
 *
 * Copyright (C) 2026 Norbert Balbierer <norbert.balbierer@oth-regensburg.de>
 */

#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>

int _fstat(int fd, struct stat *buf)
{
        return 0;
}

int _getpid()
{
        return 1;
}

int _isatty(int fd)
{
        return 0;
}

int _kill(int pid, int sig)
{
        return 0;
}


int _open (char *path, int oflag)
{
	int fd = 0;

	return fd;
}

int _write(int fd, const void *buf, size_t count)
{
	int i = 0;

	return i;
}


int _read(int fd, const void *buf, size_t count)
{
	int i = 0;
	
	return i;
}

int _close(int fd)
{
	return 0;
}

int _lseek(int fd, off_t offset, int whence)
{
	return 0;
}

