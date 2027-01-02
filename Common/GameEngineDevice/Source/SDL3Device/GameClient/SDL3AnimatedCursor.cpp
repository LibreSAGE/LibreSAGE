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

// SDL3AnimatedCursor.cpp /////////////////////////////////////////////////////
// An animated cursor of Windows (.ani, as the game's Data/Cursors) as SDL cursors: what
// LoadCursorFromFile() and the animation of Windows do for Win32Mouse.
//
// A .ani file is a RIFF file of type ACON: the header "anih", optionally "rate" (the time of
// each step in 1/60 s) and "seq " (the frame of each step), and the list "fram" of "icon"
// chunks, each a whole .cur (or .ico) file. RIFF chunks are padded to an even size.
///////////////////////////////////////////////////////////////////////////////

#include "SDL3Device/GameClient/SDL3AnimatedCursor.h"

#include <SDL3/SDL_endian.h>
#include <SDL3/SDL_mouse.h>
#include <SDL3/SDL_surface.h>

#include <stdlib.h>
#include <string.h>

namespace
{

enum
{
	ANI_FLAG_ICON = 0x1,			///< the frames are icons or cursors (not raw bitmaps)
	ANI_FLAG_SEQUENCE = 0x2,	///< there is a "seq " chunk
};

const Uint32 DEFAULT_JIFFIES = 10;

Uint16 readU16(const Uint8 *p)
{
	Uint16 value;
	memcpy(&value, p, sizeof(value));
	return SDL_Swap16LE(value);
}

Uint32 readU32(const Uint8 *p)
{
	Uint32 value;
	memcpy(&value, p, sizeof(value));
	return SDL_Swap32LE(value);
}

bool isId(const Uint8 *p, const char *id)
{
	return memcmp(p, id, 4) == 0;
}

}  // namespace

SDL3AnimatedCursor::SDL3AnimatedCursor() : m_totalJiffies(0)
{
}

SDL3AnimatedCursor::~SDL3AnimatedCursor()
{
	clear();
}

void SDL3AnimatedCursor::clear()
{
	for (size_t i = 0; i < m_frames.size(); ++i) {
		if (m_frames[i].cursor != NULL)
			SDL_DestroyCursor(m_frames[i].cursor);
		SDL_DestroySurface(m_frames[i].surface);
	}
	m_frames.clear();
	m_steps.clear();
	m_totalJiffies = 0;
}

bool SDL3AnimatedCursor::load(const void *data, size_t size)
{
	clear();

	const Uint8 *bytes = static_cast<const Uint8 *>(data);
	if (bytes == NULL || size < 12)
		return false;
	if (!isId(bytes, "RIFF") || !isId(bytes + 8, "ACON"))
		return loadCursorFile(data, size);

	size_t end = (size_t)readU32(bytes + 4) + 8;
	if (end > size)
		end = size;

	bool haveHeader = false;
	Uint32 numSteps = 0;
	Uint32 displayRate = DEFAULT_JIFFIES;
	Uint32 flags = ANI_FLAG_ICON;
	std::vector<Uint32> rates;
	std::vector<Uint32> sequence;

	size_t pos = 12;
	while (pos + 8 <= end) {
		const Uint8 *chunk = bytes + pos;
		const Uint32 chunkSize = readU32(chunk + 4);
		const size_t dataPos = pos + 8;
		if (chunkSize > end - dataPos)
			break;	// damaged: keep what was read
		const Uint8 *chunkData = bytes + dataPos;

		if (isId(chunk, "anih") && chunkSize >= 36) {
			haveHeader = true;
			numSteps = readU32(chunkData + 8);
			displayRate = readU32(chunkData + 28);
			flags = readU32(chunkData + 32);
		} else if (isId(chunk, "rate")) {
			for (Uint32 i = 0; i + 4 <= chunkSize; i += 4)
				rates.push_back(readU32(chunkData + i));
		} else if (isId(chunk, "seq ")) {
			for (Uint32 i = 0; i + 4 <= chunkSize; i += 4)
				sequence.push_back(readU32(chunkData + i));
		} else if (isId(chunk, "LIST") && chunkSize >= 4 && isId(chunkData, "fram")) {
			const size_t listEnd = dataPos + chunkSize;
			size_t framePos = dataPos + 4;
			while (framePos + 8 <= listEnd) {
				const Uint8 *frameChunk = bytes + framePos;
				const Uint32 frameSize = readU32(frameChunk + 4);
				if (frameSize > listEnd - (framePos + 8))
					break;
				if (isId(frameChunk, "icon")) {
					Frame frame;
					frame.cursor = NULL;
					frame.surface = decodeIconImage(frameChunk + 8, frameSize, &frame.hotSpotX, &frame.hotSpotY);
					if (frame.surface == NULL) {
						clear();
						return false;
					}
					m_frames.push_back(frame);
				}
				framePos += 8 + frameSize + (frameSize & 1);
			}
		}

		pos = dataPos + chunkSize + (chunkSize & 1);
	}

	// frames that are raw bitmaps (without ANI_FLAG_ICON) don't occur in the game
	if (m_frames.empty() || !(flags & ANI_FLAG_ICON)) {
		clear();
		return false;
	}

	if (!haveHeader || numSteps == 0)
		numSteps = (Uint32)m_frames.size();
	if (displayRate == 0)
		displayRate = DEFAULT_JIFFIES;

	for (Uint32 i = 0; i < numSteps; ++i) {
		Step step;
		Uint32 frame = i;
		if ((flags & ANI_FLAG_SEQUENCE) && i < sequence.size())
			frame = sequence[i];
		step.frame = (int)(frame % m_frames.size());
		step.jiffies = i < rates.size() && rates[i] != 0 ? rates[i] : displayRate;
		m_steps.push_back(step);
		m_totalJiffies += step.jiffies;
	}

	return true;
}

bool SDL3AnimatedCursor::loadCursorFile(const void *data, size_t size)
{
	Frame frame;
	frame.cursor = NULL;
	frame.surface = decodeIconImage(data, size, &frame.hotSpotX, &frame.hotSpotY);
	if (frame.surface == NULL)
		return false;
	m_frames.push_back(frame);

	Step step;
	step.frame = 0;
	step.jiffies = DEFAULT_JIFFIES;
	m_steps.push_back(step);
	m_totalJiffies = step.jiffies;
	return true;
}

bool SDL3AnimatedCursor::createCursors()
{
	for (size_t i = 0; i < m_frames.size(); ++i) {
		if (m_frames[i].cursor == NULL) {
			m_frames[i].cursor = SDL_CreateColorCursor(m_frames[i].surface, m_frames[i].hotSpotX, m_frames[i].hotSpotY);
			if (m_frames[i].cursor == NULL)
				return false;
		}
	}
	return true;
}

int SDL3AnimatedCursor::getStepAt(Uint64 milliseconds) const
{
	if (m_steps.empty() || m_totalJiffies == 0)
		return 0;

	Uint64 jiffies = (milliseconds * 60 / 1000) % m_totalJiffies;
	for (size_t i = 0; i < m_steps.size(); ++i) {
		if (jiffies < m_steps[i].jiffies)
			return (int)i;
		jiffies -= m_steps[i].jiffies;
	}
	return (int)m_steps.size() - 1;
}

SDL_Cursor *SDL3AnimatedCursor::getCursorAt(Uint64 milliseconds) const
{
	if (m_steps.empty())
		return NULL;
	return m_frames[m_steps[getStepAt(milliseconds)].frame].cursor;
}

SDL_Surface *SDL3AnimatedCursor::decodeIconImage(const void *data, size_t size, int *hotSpotX, int *hotSpotY)
{
	const Uint8 *bytes = static_cast<const Uint8 *>(data);

	// ICONDIR and the first ICONDIRENTRY. The first field is reserved and should be 0, but Windows
	// doesn't mind: Beam.ani of The Battle for Middle-earth has another value there.
	if (bytes == NULL || size < 6 + 16)
		return NULL;
	const Uint16 type = readU16(bytes + 2);	// 1: icon, 2: cursor
	if ((type != 1 && type != 2) || readU16(bytes + 4) == 0)
		return NULL;
	const Uint8 *entry = bytes + 6;
	const Uint32 imageSize = readU32(entry + 8);
	const Uint32 imageOffset = readU32(entry + 12);
	if (imageOffset > size || imageSize > size - imageOffset || imageSize < 40)
		return NULL;

	// a DIB without file header (PNG images don't occur in the game): BITMAPINFOHEADER, the
	// palette, the colours, then the AND mask; the height counts both
	const Uint8 *image = bytes + imageOffset;
	const Uint32 headerSize = readU32(image);
	const Sint32 width = (Sint32)readU32(image + 4);
	const Sint32 doubleHeight = (Sint32)readU32(image + 8);
	const Uint16 bitCount = readU16(image + 14);
	const Uint32 compression = readU32(image + 16);
	const Uint32 colorsUsed = readU32(image + 32);
	if (headerSize < 40 || headerSize > imageSize || compression != 0 /* BI_RGB */)
		return NULL;
	if (bitCount != 1 && bitCount != 4 && bitCount != 8 && bitCount != 24 && bitCount != 32)
		return NULL;
	const int height = abs(doubleHeight) / 2;
	const bool bottomUp = doubleHeight > 0;
	if (width <= 0 || width > 256 || height <= 0 || height > 256)
		return NULL;

	// as in Windows, the hot spot of an icon is its centre
	int hotX = type == 2 ? readU16(entry + 4) : width / 2;
	int hotY = type == 2 ? readU16(entry + 6) : height / 2;

	const Uint32 numColors = bitCount <= 8 ? (colorsUsed != 0 ? colorsUsed : 1u << bitCount) : 0;
	if (numColors > 256)
		return NULL;
	const size_t colorStride = ((width * bitCount + 31) / 32) * 4;
	const size_t maskStride = ((width + 31) / 32) * 4;
	const size_t colorPos = headerSize + numColors * 4;
	const size_t maskPos = colorPos + colorStride * height;
	if (maskPos > imageSize)
		return NULL;
	const bool haveMask = maskPos + maskStride * height <= imageSize;
	const Uint8 *palette = image + headerSize;

	// 32 bit images with alpha ignore the mask
	bool useAlpha = false;
	if (bitCount == 32) {
		for (int y = 0; y < height && !useAlpha; ++y)
			for (int x = 0; x < width && !useAlpha; ++x)
				useAlpha = image[colorPos + y * colorStride + x * 4 + 3] != 0;
	}

	SDL_Surface *surface = SDL_CreateSurface(width, height, SDL_PIXELFORMAT_ARGB8888);
	if (surface == NULL)
		return NULL;

	for (int y = 0; y < height; ++y) {
		const int row = bottomUp ? height - 1 - y : y;
		const Uint8 *colors = image + colorPos + row * colorStride;
		const Uint8 *mask = image + maskPos + row * maskStride;
		Uint32 *out = (Uint32 *)((Uint8 *)surface->pixels + y * surface->pitch);
		for (int x = 0; x < width; ++x) {
			Uint32 b = 0, g = 0, r = 0, a = 255;
			if (bitCount <= 8) {
				Uint32 index;
				if (bitCount == 1)
					index = (colors[x >> 3] >> (7 - (x & 7))) & 0x1;
				else if (bitCount == 4)
					index = (colors[x >> 1] >> ((x & 1) ? 0 : 4)) & 0xF;
				else
					index = colors[x];
				if (index < numColors) {
					b = palette[index * 4 + 0];
					g = palette[index * 4 + 1];
					r = palette[index * 4 + 2];
				}
			} else {
				const Uint8 *pixel = colors + x * (bitCount / 8);
				b = pixel[0];
				g = pixel[1];
				r = pixel[2];
				if (useAlpha)
					a = pixel[3];
			}
			// a set mask bit is transparent; where the colour isn't black Windows would invert the
			// screen, which SDL can't
			if (!useAlpha && haveMask && ((mask[x >> 3] >> (7 - (x & 7))) & 0x1)) {
				a = 0;
				r = g = b = 0;
			}
			out[x] = (a << 24) | (r << 16) | (g << 8) | b;
		}
	}

	if (hotX >= width)
		hotX = width - 1;
	if (hotY >= height)
		hotY = height - 1;
	if (hotSpotX != NULL)
		*hotSpotX = hotX;
	if (hotSpotY != NULL)
		*hotSpotY = hotY;
	return surface;
}
