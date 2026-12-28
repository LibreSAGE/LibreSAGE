/*
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2026 Stephan Vedder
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

// <process.h> of the Visual C++ runtime, for Unix.

#ifndef PROCESS_COMPAT_H
#define PROCESS_COMPAT_H

// The programs that the game starts (WorldBuilder.exe) exist only for Windows.
#define _P_NOWAIT 1
inline int _spawnl(int mode, const char *program, ...) { return -1; }

#endif // PROCESS_COMPAT_H
