/*
**	Command & Conquer Generals(tm)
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

// What the main of the game (Main/WinMain.cpp) defines for the engine, for tests that link
// the engine's libraries.

#include <windows.h>

#include "Lib/BaseType.h"

HINSTANCE ApplicationHInstance = NULL;
HWND ApplicationHWnd = NULL;

// The debug log of the Debug and Internal builds has it in its name.
static char noAppPrefix[] = "";
char *gAppPrefix = noAppPrefix;

const Char *g_strFile = "data\\Generals.str";
const Char *g_csfFile = "data\\%s\\Generals.csf";

#ifdef _WINDOWS
// StackDump takes its address.
int APIENTRY WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
	return 0;
}
#endif
