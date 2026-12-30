/*
**	Command & Conquer Generals(tm)
**	Command & Conquer Generals Zero Hour(tm)
**	The Battle for Middle-earth(tm)
**	Copyright 2025 Electronic Arts Inc.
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

// FILE: StringBase.cpp /////////////////////////////////////////////////////////////////////////////
// Desc:   What AsciiString and UnicodeString have in common, as in The Battle for Middle-earth.
///////////////////////////////////////////////////////////////////////////////////////////////////

#include "StringBase.h"
#include "Common/GameMemory.h"

//-----------------------------------------------------------------------------
template <class CharT>
inline CharT* skipSeps(CharT* p, const CharT* seps)
{
	while (*p && StringTraits<CharT>::find(seps, *p) != NULL)
		++p;
	return p;
}

//-----------------------------------------------------------------------------
template <class CharT>
inline CharT* skipNonSeps(CharT* p, const CharT* seps)
{
	while (*p && StringTraits<CharT>::find(seps, *p) == NULL)
		++p;
	return p;
}

//-----------------------------------------------------------------------------
template <class CharT>
inline CharT* skipWhitespace(CharT* p)
{
	while (*p && StringTraits<CharT>::isSpace(*p))
		++p;
	return p;
}

// -----------------------------------------------------
template <class CharT>
void StringBase<CharT>::freeBytes(StringData* data)
{
	TheDynamicMemoryAllocator->freeBytes(data);
}

// -----------------------------------------------------
#ifdef _DEBUG
template <class CharT>
void StringBase<CharT>::validate() const
{
	if (!m_data) return;
	DEBUG_ASSERTCRASH(m_data->m_refCount > 0, ("m_refCount is zero"));
	DEBUG_ASSERTCRASH(m_data->m_refCount < 32000, ("m_refCount is suspiciously large"));
	DEBUG_ASSERTCRASH(m_data->m_numCharsAllocated > 0, ("m_numCharsAllocated is zero"));
//	DEBUG_ASSERTCRASH(m_data->m_numCharsAllocated < 1024, ("m_numCharsAllocated suspiciously large"));
	DEBUG_ASSERTCRASH(StringTraits<CharT>::length(m_data->peek())+1 <= m_data->m_numCharsAllocated,("str is too long (%d) for storage",StringTraits<CharT>::length(m_data->peek())+1));
}
#endif

// -----------------------------------------------------
template <class CharT>
void StringBase<CharT>::debugIgnoreLeaks()
{
#ifdef MEMORYPOOL_DEBUG
	if (m_data)
	{
		TheDynamicMemoryAllocator->debugIgnoreLeaksForThisBlock(m_data);
	}
	else
	{
		DEBUG_LOG(("cannot ignore the leak (no data)\n"));
	}
#endif
}

// -----------------------------------------------------
template <class CharT>
void StringBase<CharT>::ensureUniqueBufferOfSize(int numCharsNeeded, Bool preserveData, const CharT* strToCopy, const CharT* strToCat)
{
	validate();

	if (m_data &&
			m_data->m_refCount == 1 &&
			m_data->m_numCharsAllocated >= numCharsNeeded)
	{
		// no buffer manhandling is needed (it's already large enough, and unique to us)
		// strToCopy can point into our own buffer (e.g. in nextToken), so the two may overlap
		if (strToCopy)
			memmove(m_data->peek(), strToCopy, (StringTraits<CharT>::length(strToCopy) + 1)*sizeof(CharT));
		// so can strToCat (a string added to itself): strcat() would overwrite the end it looks for
		if (strToCat)
			memmove(m_data->peek() + StringTraits<CharT>::length(m_data->peek()), strToCat, (StringTraits<CharT>::length(strToCat) + 1)*sizeof(CharT));
		return;
	}

	int minBytes = sizeof(StringData) + numCharsNeeded*sizeof(CharT);
	if (minBytes > MAX_LEN)
		throw ERROR_OUT_OF_MEMORY;

	int actualBytes = TheDynamicMemoryAllocator->getActualAllocationSize(minBytes);
	StringData* newData = (StringData*)TheDynamicMemoryAllocator->allocateBytesDoNotZero(actualBytes, StringTraits<CharT>::allocationTag());
	newData->m_refCount = 1;
	newData->m_numCharsAllocated = (actualBytes - sizeof(StringData))/sizeof(CharT);
#if defined(_DEBUG) || defined(_INTERNAL)
	newData->m_debugptr = newData->peek();	// just makes it easier to read in the debugger
#endif

	if (m_data && preserveData)
		StringTraits<CharT>::copy(newData->peek(), m_data->peek());
	else
		newData->peek()[0] = 0;

	// do these BEFORE releasing the old buffer, so that self-copies
	// or self-cats will work correctly.
	if (strToCopy)
		StringTraits<CharT>::copy(newData->peek(), strToCopy);
	if (strToCat)
		StringTraits<CharT>::append(newData->peek(), strToCat);

	releaseBuffer();
	m_data = newData;

	validate();
}

// -----------------------------------------------------
template <class CharT>
CharT*  StringBase<CharT>::getBufferForRead(Int len)
{
	validate();
	DEBUG_ASSERTCRASH(len>0, ("No need to allocate 0 len strings."));
	ensureUniqueBufferOfSize(len + 1, false, NULL, NULL);
	validate();
	return peek();
}

// -----------------------------------------------------
template <class CharT>
void StringBase<CharT>::trim()
{
	validate();

	if (m_data)
	{
		CharT *c = peek();

		//	Strip leading white space from the string.
		c = skipWhitespace(c);
		if (c != peek())
		{
			set(c);
		}

		if (m_data) // another check, because the previous set() could erase m_data
		{
			//	Clip trailing white space from the string.
			int len = StringTraits<CharT>::length(peek());
			for (int index = len-1; index >= 0; index--)
			{
				if (StringTraits<CharT>::isSpace(getCharAt(index)))
				{
					removeLastChar();
				}
				else
				{
					break;
				}
			}
		}
	}
	validate();
}

// -----------------------------------------------------
template <class CharT>
void StringBase<CharT>::toLower()
{
	validate();
	if (m_data)
	{
		ensureUniqueBufferOfSize(getLength() + 1, true, NULL, NULL);
		for (CharT* c = peek(); *c; ++c)
			*c = StringTraits<CharT>::toLower(*c);
	}
	validate();
}

// -----------------------------------------------------
template <class CharT>
void StringBase<CharT>::removeLastChar()
{
	validate();
	if (m_data)
	{
		int len = StringTraits<CharT>::length(peek());
		if (len > 0)
		{
			ensureUniqueBufferOfSize(len+1, true, NULL, NULL);
			peek()[len - 1] = 0;
		}
	}
	validate();
}

// -----------------------------------------------------
template <class CharT>
void StringBase<CharT>::format(const CharT* format, ...)
{
	validate();
	va_list args;
  va_start(args, format);
	format_va(format, args);
  va_end(args);
	validate();
}

// -----------------------------------------------------
template <class CharT>
void StringBase<CharT>::format_va(const StringBase& format, va_list args)
{
	validate();
	CharT buf[MAX_FORMAT_BUF_LEN];
  if (StringTraits<CharT>::format(buf, sizeof(buf)/sizeof(CharT)-1, format.str(), args) < 0)
			throw ERROR_OUT_OF_MEMORY;
	set(buf);
	validate();
}

// -----------------------------------------------------
template <class CharT>
void StringBase<CharT>::format_va(const CharT* format, va_list args)
{
	validate();
	CharT buf[MAX_FORMAT_BUF_LEN];
  if (StringTraits<CharT>::format(buf, sizeof(buf)/sizeof(CharT)-1, format, args) < 0)
			throw ERROR_OUT_OF_MEMORY;
	set(buf);
	validate();
}

// -----------------------------------------------------
template <class CharT>
Bool StringBase<CharT>::startsWith(const CharT* p) const
{
	if (*p == 0)
		return true;	// everything starts with the empty string

	int lenThis = getLength();
	int lenThat = StringTraits<CharT>::length(p);
	if (lenThis < lenThat)
		return false;	// that must be smaller than this

	return StringTraits<CharT>::compare(peek(), p, lenThat) == 0;
}

// -----------------------------------------------------
template <class CharT>
Bool StringBase<CharT>::startsWithNoCase(const CharT* p) const
{
	if (*p == 0)
		return true;	// everything starts with the empty string

	int lenThis = getLength();
	int lenThat = StringTraits<CharT>::length(p);
	if (lenThis < lenThat)
		return false;	// that must be smaller than this

	return StringTraits<CharT>::compareNoCase(peek(), p, lenThat) == 0;
}

// -----------------------------------------------------
template <class CharT>
Bool StringBase<CharT>::endsWith(const CharT* p) const
{
	if (*p == 0)
		return true;	// everything ends with the empty string

	int lenThis = getLength();
	int lenThat = StringTraits<CharT>::length(p);
	if (lenThis < lenThat)
		return false;	// that must be smaller than this

	return StringTraits<CharT>::compare(peek() + lenThis - lenThat, p, lenThat) == 0;
}

// -----------------------------------------------------
template <class CharT>
Bool StringBase<CharT>::endsWithNoCase(const CharT* p) const
{
	if (*p == 0)
		return true;	// everything ends with the empty string

	int lenThis = getLength();
	int lenThat = StringTraits<CharT>::length(p);
	if (lenThis < lenThat)
		return false;	// that must be smaller than this

	return StringTraits<CharT>::compareNoCase(peek() + lenThis - lenThat, p, lenThat) == 0;
}

//-----------------------------------------------------------------------------
template <class CharT>
Bool StringBase<CharT>::isNone() const
{
	static const CharT none[] = { 'N', 'o', 'n', 'e', 0 };
	return m_data && StringTraits<CharT>::compareNoCase(peek(), none) == 0;
}

//-----------------------------------------------------------------------------
template <class CharT>
Bool StringBase<CharT>::nextToken(StringBase* tok, const CharT* separators)
{
	DEBUG_ASSERTCRASH(tok != this, ("Tokenizer and Token cannot be the same object"));

	if (this->isEmpty())
	{
		tok->clear();
		return false;
	}

	static const CharT whitespace[] = { ' ', '\n', '\r', '\t', 0 };
	if (separators == NULL)
		separators = whitespace;

	CharT* start = skipSeps(peek(), separators);
	CharT* end = skipNonSeps(start, separators);

	if (end > start)
	{
		Int len = end - start;
		CharT* tmp = tok->getBufferForRead(len + 1);
		memcpy(tmp, start, len*sizeof(CharT));
		tmp[len] = 0;

		this->set(end);

		return true;
	}
	else
	{
		this->clear();
		tok->clear();
		return false;
	}
}

// -----------------------------------------------------
template class StringBase<char>;
template class StringBase<WideChar>;
