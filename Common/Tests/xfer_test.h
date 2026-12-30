/*
**	Command & Conquer Generals(tm)
**	Command & Conquer Generals Zero Hour(tm)
**	The Battle for Middle-earth(tm)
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

// What the tests of xfer share: an Xfer in memory, and the bytes of a file.

#pragma once

#include <gtest/gtest.h>

#include <stdio.h>
#include <string.h>

#include <string>

#include "Common/Xfer.h"

// Writes to and reads from memory, with nothing but the library.
class MemoryXfer : public Xfer
{
public:
	MemoryXfer(XferMode mode, const std::string& bytes = "") : m_bytes(bytes), m_position(0) { m_xferMode = mode; }

	virtual void open(AsciiString identifier) { Xfer::open(identifier); }
	virtual void close() {}
	virtual Int beginBlock() { return 0; }
	virtual void endBlock() {}
	virtual void skip(Int dataSize) { m_position += dataSize; }
	virtual void xferSnapshot(Snapshot *) {}

	const std::string& bytes() const { return m_bytes; }
	bool atEnd() const { return m_position == m_bytes.size(); }

protected:
	virtual void xferImplementation(void *data, Int dataSize)
	{
		if (m_xferMode == XFER_LOAD) {
			ASSERT_LE(m_position + dataSize, m_bytes.size());
			memcpy(data, m_bytes.data() + m_position, dataSize);
			m_position += dataSize;
		} else {
			m_bytes.append((const char *)data, dataSize);
		}
	}

private:
	std::string m_bytes;
	size_t m_position;
};

template <size_t N> std::string bytes(const char (&text)[N]) { return std::string(text, N - 1); }

inline std::string readFile(const char *name)
{
	std::string content;
	FILE *file = fopen(name, "rb");
	EXPECT_TRUE(file != NULL) << name;
	if (file != NULL) {
		for (int c = fgetc(file); c != EOF; c = fgetc(file))
			content += (char)c;
		fclose(file);
	}
	return content;
}
