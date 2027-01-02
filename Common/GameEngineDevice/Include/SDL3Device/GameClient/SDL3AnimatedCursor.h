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

// SDL3AnimatedCursor.h ///////////////////////////////////////////////////////
// An animated cursor of Windows (.ani, as the game's Data/Cursors) as SDL cursors: what
// LoadCursorFromFile() and the animation of Windows do for Win32Mouse.
///////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef __SDL3ANIMATEDCURSOR_H_
#define __SDL3ANIMATEDCURSOR_H_

#include <SDL3/SDL_stdinc.h>

#include <stddef.h>
#include <vector>

struct SDL_Cursor;
struct SDL_Surface;

class SDL3AnimatedCursor
{
public:
	SDL3AnimatedCursor();
	~SDL3AnimatedCursor();

	/// Reads a .ani file, or a .cur file as a cursor with one frame. FALSE if it is no cursor of
	/// Windows (or is damaged).
	bool load(const void *data, size_t size);

	/// Creates the SDL cursors of the frames (needs SDL's video subsystem).
	bool createCursors();

	int getNumFrames() const { return (int)m_frames.size(); }
	int getNumSteps() const { return (int)m_steps.size(); }
	SDL_Surface *getFrameSurface(int frame) const { return m_frames[frame].surface; }
	int getHotSpotX(int frame) const { return m_frames[frame].hotSpotX; }
	int getHotSpotY(int frame) const { return m_frames[frame].hotSpotY; }

	/// The step shown the given milliseconds after the cursor was set (the animation loops).
	int getStepAt(Uint64 milliseconds) const;
	/// The frame of a step.
	int getStepFrame(int step) const { return m_steps[step].frame; }
	/// The SDL cursor shown the given milliseconds after the cursor was set.
	SDL_Cursor *getCursorAt(Uint64 milliseconds) const;

	/// Decodes the first image of an icon or cursor file (.ico, .cur) into an ARGB surface,
	/// with the hot spot of a cursor (the centre for an icon). NULL if it can't.
	static SDL_Surface *decodeIconImage(const void *data, size_t size, int *hotSpotX, int *hotSpotY);

private:
	void clear();
	bool loadCursorFile(const void *data, size_t size);

	struct Frame
	{
		SDL_Surface *surface;
		SDL_Cursor *cursor;
		int hotSpotX;
		int hotSpotY;
	};
	struct Step
	{
		int frame;				///< index into m_frames
		Uint32 jiffies;		///< how long it is shown, in 1/60 s
	};

	std::vector<Frame> m_frames;
	std::vector<Step> m_steps;
	Uint32 m_totalJiffies;	///< the length of the whole animation
};

#endif // __SDL3ANIMATEDCURSOR_H_
