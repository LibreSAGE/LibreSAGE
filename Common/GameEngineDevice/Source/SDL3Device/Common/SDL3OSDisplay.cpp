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

// SDL3OSDisplay.cpp //////////////////////////////////////////////////////////
// The message box of the operating system, through SDL3 (as Win32OSDisplay).
///////////////////////////////////////////////////////////////////////////////

#include <SDL3/SDL_endian.h>
#include <SDL3/SDL_messagebox.h>
#include <SDL3/SDL_stdinc.h>

#include "Common/OSDisplay.h"
#include "Common/SubsystemInterface.h"
#include "Common/STLTypedefs.h"
#include "Common/AsciiString.h"
#include "Common/UnicodeString.h"
#include "GameClient/GameText.h"

// The text of the game (UTF-16) as UTF-8, for SDL. Free with SDL_free().
static char *toUTF8(const UnicodeString& text)
{
#if SDL_BYTEORDER == SDL_LIL_ENDIAN
	const char *encoding = "UTF-16LE";
#else
	const char *encoding = "UTF-16BE";
#endif
	return SDL_iconv_string("UTF-8", encoding, (const char *)text.str(), (text.getLength() + 1) * sizeof(WideChar));
}

//-------------------------------------------------------------------------------------------------
OSDisplayButtonType OSDisplayWarningBox(AsciiString p, AsciiString m, UnsignedInt buttonFlags, UnsignedInt otherFlags)
{
	if (!TheGameText) {
		return OSDBT_ERROR;
	}

	UnicodeString promptStr = TheGameText->fetch(p);
	UnicodeString mesgStr = TheGameText->fetch(m);

	// the icon; the flags share bits (OSDOF_ERRORICON = OSDOF_INFORMATIONICON | OSDOF_SYSTEMMODAL)
	SDL_MessageBoxFlags flags = 0;
	if ((otherFlags & OSDOF_ERRORICON) == OSDOF_ERRORICON || (otherFlags & OSDOF_STOPICON) == OSDOF_STOPICON) {
		flags = SDL_MESSAGEBOX_ERROR;
	} else if (BitCheck(otherFlags, OSDOF_EXCLAMATIONICON)) {
		flags = SDL_MESSAGEBOX_WARNING;
	} else if (BitCheck(otherFlags, OSDOF_INFORMATIONICON)) {
		flags = SDL_MESSAGEBOX_INFORMATION;
	}

	// OK, and Cancel if asked for (MB_OK or MB_OKCANCEL)
	SDL_MessageBoxButtonData buttons[2];
	int numButtons = 0;
	buttons[numButtons].flags = SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT;
	buttons[numButtons].buttonID = OSDBT_OK;
	buttons[numButtons].text = "OK";
	++numButtons;
	if (BitCheck(buttonFlags, OSDBT_CANCEL)) {
		buttons[numButtons].flags = SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT;
		buttons[numButtons].buttonID = OSDBT_CANCEL;
		buttons[numButtons].text = "Cancel";
		++numButtons;
	}

	char *prompt = toUTF8(promptStr);
	char *mesg = toUTF8(mesgStr);

	SDL_MessageBoxData data;
	SDL_zero(data);
	data.flags = flags;
	data.window = NULL;
	data.title = prompt ? prompt : "";
	data.message = mesg ? mesg : "";
	data.numbuttons = numButtons;
	data.buttons = buttons;

	int buttonID = OSDBT_CANCEL;
	if (!SDL_ShowMessageBox(&data, &buttonID)) {
		buttonID = OSDBT_CANCEL;
	}

	SDL_free(prompt);
	SDL_free(mesg);

	// @todo Make this return more than just ok/cancel - jkmcd
	if (buttonID == OSDBT_OK) {
		return OSDBT_OK;
	}
	return OSDBT_CANCEL;
}
