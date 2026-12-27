/*
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2025 Electronic Arts Inc.
**
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

// The Windows clock and sleep functions, for Unix: milliseconds of the monotonic clock as a
// 32-bit count that wraps like on Windows.

#ifndef TIME_COMPAT_H
#define TIME_COMPAT_H

#ifdef _UNIX

#include <time.h>

inline unsigned long timeGetTime(void)
{
	timespec now;
	clock_gettime(CLOCK_MONOTONIC, &now);
	return (unsigned int)(now.tv_sec * 1000 + now.tv_nsec / 1000000);
}

inline unsigned long GetTickCount(void) { return timeGetTime(); }

// The clock always has millisecond precision.
typedef unsigned int MMRESULT;
#define TIMERR_NOERROR 0
inline MMRESULT timeBeginPeriod(unsigned int) { return TIMERR_NOERROR; }
inline MMRESULT timeEndPeriod(unsigned int) { return TIMERR_NOERROR; }

inline void Sleep(unsigned long ms)
{
	timespec t = { (time_t)(ms / 1000), (long)(ms % 1000) * 1000000L };
	nanosleep(&t, NULL);
}

#endif

#endif // TIME_COMPAT_H
