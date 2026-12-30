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

// FILE: StringBase.h /////////////////////////////////////////////////////////////////////////////
// Desc:   What AsciiString and UnicodeString have in common, as in The Battle for Middle-earth.
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef STRINGBASE_H
#define STRINGBASE_H

#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <wctype.h>
#include "Lib/BaseType.h"
#include "Common/Debug.h"
#include "Common/Errors.h"

#include "windows.h"

// -----------------------------------------------------
/**
	The functions of the C runtime for each type of character.
*/
template <class CharT> struct StringTraits;

template <> struct StringTraits<char>
{
	static inline int length(const char* s) { return strlen(s); }
	static inline void copy(char* to, const char* from) { strcpy(to, from); }
	static inline void append(char* to, const char* from) { strcat(to, from); }
	static inline int compare(const char* a, const char* b) { return strcmp(a, b); }
	static inline int compare(const char* a, const char* b, int count) { return strncmp(a, b, count); }
	static inline int compareNoCase(const char* a, const char* b) { return _stricmp(a, b); }
	static inline int compareNoCase(const char* a, const char* b, int count) { return strnicmp(a, b, count); }
	static inline const char* find(const char* s, char c) { return strchr(s, c); }
	static inline const char* reverseFind(const char* s, char c) { return strrchr(s, c); }
	static inline Bool isSpace(char c) { return isspace(c) != 0; }
	static inline char toLower(char c) { return (char)tolower(c); }
	static inline const char* allocationTag() { return "STR_AsciiString::ensureUniqueBufferOfSize"; }	// see debugSingleBlockReportLeak
	static inline int format(char* buffer, int count, const char* format, va_list args) { return _vsnprintf(buffer, count, format, args); }
};

template <> struct StringTraits<WideChar>
{
	static inline int length(const WideChar* s) { return wcslen(s); }
	static inline void copy(WideChar* to, const WideChar* from) { wcscpy(to, from); }
	static inline void append(WideChar* to, const WideChar* from) { wcscat(to, from); }
	static inline int compare(const WideChar* a, const WideChar* b) { return wcscmp(a, b); }
	static inline int compare(const WideChar* a, const WideChar* b, int count) { return wcsncmp(a, b, count); }
	static inline int compareNoCase(const WideChar* a, const WideChar* b) { return _wcsicmp(a, b); }
	static inline int compareNoCase(const WideChar* a, const WideChar* b, int count) { return _wcsnicmp(a, b, count); }
	static inline const WideChar* find(const WideChar* s, WideChar c) { return wcschr(s, c); }
	static inline const WideChar* reverseFind(const WideChar* s, WideChar c) { return wcsrchr(s, c); }
	static inline Bool isSpace(WideChar c) { return iswspace(c) != 0; }
	static inline WideChar toLower(WideChar c) { return (WideChar)towlower(c); }
	static inline const char* allocationTag() { return "STR_UnicodeString::ensureUniqueBufferOfSize"; }
	static inline int format(WideChar* buffer, int count, const WideChar* format, va_list args) { return _vsnwprintf(buffer, count, format, args); }
};

// -----------------------------------------------------
/**
	A string whose copies share the text until one of them changes it. Use AsciiString or
	UnicodeString.
*/
template <class CharT>
class StringBase
{
private:
	
	// Note, this is a Plain Old Data Structure... don't
	// add a ctor/dtor, 'cuz they won't ever be called.
	struct StringData
	{
#if defined(_DEBUG) || defined(_INTERNAL)
		const CharT* m_debugptr;	// just makes it easier to read in the debugger
#endif
		unsigned short	m_refCount;						// reference count
		unsigned short	m_numCharsAllocated;  // length of data allocated
		// CharT m_stringdata[];

		inline CharT* peek() { return (CharT*)(this+1); }
	};

	#ifdef _DEBUG
	void validate() const;
	#else
	inline void validate() const { }
	#endif

	// Several threads can share a text. The count is not a DWORD, but the lower half of one.
	static inline void addReference(StringData* data) { InterlockedIncrement((LONG *)&data->m_refCount); }
	static inline Bool isLastReference(StringData* data) { return (InterlockedDecrement((LONG *)&data->m_refCount) & 0xffff) == 0; }

	void freeBytes(StringData* data);

protected:
	StringData* m_data;   // pointer to ref counted string data

	CharT* peek() const;
	void releaseBuffer();
	void ensureUniqueBufferOfSize(int numCharsNeeded, Bool preserveData, const CharT* strToCpy, const CharT* strToCat);

public:

	enum 
	{ 
		MAX_FORMAT_BUF_LEN = 2048,		///< max total len of string created by format/format_va
		MAX_LEN = 32767							///< max total len of any string, in chars
	};


	/**
		Default constructor -- construct a new, empty string.
	*/
	StringBase();
	/**
		Copy constructor -- make this string identical to the
		other string. (This is actually quite efficient, because
		they will simply share the same string and increment the
		refcount.)
	*/
	StringBase(const StringBase& stringSrc);
	/**
		Constructor -- from a literal string. Constructs a string
		with the given string. Note that a copy of the string is made;
		the input ptr is not saved. 
	*/
	explicit StringBase(const CharT* s);

	/**
		Destructor. Not too exciting... clean up the works and such.
	*/
	~StringBase();

	/**
		Return the length, in characters (not bytes!), of the string.
	*/
	int getLength() const;
	/**
		Return true iff the length of the string is zero. Equivalent
		to (getLength() == 0) but slightly more efficient.
	*/
	Bool isEmpty() const;
	/**
		Make the string empty. Equivalent to (str = "") but slightly more efficient.
	*/
	void clear();

	/**
		Return the character and the given (zero-based) index into the string.
		No range checking is done (except in debug mode).
	*/
	CharT getCharAt(int index) const;
	/**
		Return a pointer to the (null-terminated) string. Note that this is 
		a const pointer: do NOT change this! It is imperative that it be 
		impossible (or at least, really difficuly) for someone to change our
		private data, since it might be shared amongst other strings.
	*/
	const CharT* str() const;

	/**
		Makes sure there is room for a string of len+1 characters, and
		returns a pointer to the string buffer.  This ensures that the
		string buffer is NOT shared.  This is intended for the file reader, 
		that is reading new strings in from a file. jba.
	*/
	CharT* getBufferForRead(Int len);

	/**
		Replace the contents of self with the given string.
		(This is actually quite efficient, because
		they will simply share the same string and increment the
		refcount.)
	*/
	void set(const StringBase& stringSrc);
	/**
		Replace the contents of self with the given string.
		Note that a copy of the string is made; the input ptr is not saved.
	*/
	void set(const CharT* s);

	/**
		Concatenate the given string onto self.
	*/
	void concat(const StringBase& stringSrc);
	/**
		Concatenate the given string onto self.
	*/
	void concat(const CharT* s);
	/**
		Concatenate the given character onto self.
	*/
	void concat(const CharT c);

	/**
	  Remove leading and trailing whitespace from the string.
	*/
	void trim( void );

	/**
	  Make the string lowercase
	*/
	void toLower( void );

	/**
		Remove the final character in the string. If the string is empty,
		do nothing. (This is a rather dorky method, but used a lot in 
		text editing, thus its presence here.)
	*/
	void removeLastChar();

	/**
		Analogous to sprintf() -- this formats a string according to the
		given sprintf-style format string (and the variable argument list)
		and stores the result in self.
	*/
	void format(const CharT* format, ...);
	/**
		Identical to format(), but takes a va_list rather than
		a variable argument list. (i.e., analogous to vsprintf.)
	*/
	void format_va(const StringBase& format, va_list args);
	void format_va(const CharT* format, va_list args);

	/**
		Conceptually identical to strcmp() and wcscmp().
	*/
	int compare(const StringBase& stringSrc) const;
	/**
		Conceptually identical to strcmp() and wcscmp().
	*/
	int compare(const CharT* s) const;
	/**
		Conceptually identical to _stricmp() and _wcsicmp().
	*/
	int compareNoCase(const StringBase& stringSrc) const;
	/**
		Conceptually identical to _stricmp() and _wcsicmp().
	*/
	int compareNoCase(const CharT* s) const;

	/**
		Conceptually identical to strchr() and wcschr().
	*/
	const CharT* find(CharT c) const;

	/**
		Conceptually identical to strrchr() and wcsrchr().
	*/
	const CharT* reverseFind(CharT c) const;

	/**
		return true iff self starts with the given string.
	*/
	Bool startsWith(const CharT* p) const;
	inline Bool startsWith(const StringBase& stringSrc) const { return startsWith(stringSrc.str()); }

	/**
		return true iff self starts with the given string. (case insensitive)
	*/
	Bool startsWithNoCase(const CharT* p) const;
	inline Bool startsWithNoCase(const StringBase& stringSrc) const { return startsWithNoCase(stringSrc.str()); }

	/**
		return true iff self ends with the given string.
	*/
	Bool endsWith(const CharT* p) const;
	Bool endsWith(const StringBase& stringSrc) const { return endsWith(stringSrc.str()); }

	/**
		return true iff self ends with the given string. (case insensitive)
	*/
	Bool endsWithNoCase(const CharT* p) const;
	Bool endsWithNoCase(const StringBase& stringSrc) const { return endsWithNoCase(stringSrc.str()); }

	/**
		conceptually similar to strtok():

		extract the next seps-delimited token from the front
		of 'this' and copy it into 'token', returning true if a nonempty
		token was found. (note that this modifies 'this' as well, stripping
		the token off!)
	*/
	Bool nextToken(StringBase* token, const CharT* seps = NULL);

	/**
		return true iff the string is "NONE" (case-insensitive).
		Hey, hokey, but we use it a ton.
	*/
	Bool isNone() const;

	Bool isNotEmpty() const { return !isEmpty(); }
	Bool isNotNone() const { return !isNone(); }

	void debugIgnoreLeaks();

};

// -----------------------------------------------------
template <class CharT>
inline CharT* StringBase<CharT>::peek() const
{
	DEBUG_ASSERTCRASH(m_data, ("null string ptr"));
	validate();
	return m_data->peek();
}

// -----------------------------------------------------
template <class CharT>
inline StringBase<CharT>::StringBase() : m_data(0)
{
	validate();
}

// -----------------------------------------------------
template <class CharT>
inline StringBase<CharT>::StringBase(const CharT* s) : m_data(0)
{
	//DEBUG_ASSERTCRASH(isMemoryManagerOfficiallyInited(), ("Initializing strings prior to main (ie, as static vars) can cause memory leak reporting problems. Are you sure you want to do this?\n"));
	int len = (s)?StringTraits<CharT>::length(s):0;
	if (len)
	{
		ensureUniqueBufferOfSize(len + 1, false, s, NULL);
	}
	validate();
}

// -----------------------------------------------------
template <class CharT>
inline StringBase<CharT>::StringBase(const StringBase& stringSrc) : m_data(stringSrc.m_data)
{
	if (m_data)
		addReference(m_data);
	validate();
}

// -----------------------------------------------------
template <class CharT>
inline void StringBase<CharT>::releaseBuffer()
{
	validate();
	if (m_data)
	{
		if (isLastReference(m_data))
			freeBytes(m_data);
		m_data = 0;
	}
	validate();
}

// -----------------------------------------------------
template <class CharT>
inline StringBase<CharT>::~StringBase()
{
	validate();
	releaseBuffer();
}

// -----------------------------------------------------
template <class CharT>
inline int StringBase<CharT>::getLength() const
{
	validate();
	return m_data ? StringTraits<CharT>::length(peek()) : 0;
}

// -----------------------------------------------------
template <class CharT>
inline Bool StringBase<CharT>::isEmpty() const
{
	validate();
	return m_data == NULL || peek()[0] == 0;
}

// -----------------------------------------------------
template <class CharT>
inline void StringBase<CharT>::clear()
{
	validate();
	releaseBuffer();
	validate();
}

// -----------------------------------------------------
template <class CharT>
inline CharT StringBase<CharT>::getCharAt(int index) const
{
	DEBUG_ASSERTCRASH(index >= 0 && index < getLength(), ("bad index in getCharAt"));
	validate();
	return m_data ? peek()[index] : 0;
}

// -----------------------------------------------------
template <class CharT>
inline const CharT* StringBase<CharT>::str() const
{
	validate();
	static const CharT TheNullChr = 0;
	return m_data ? peek() : &TheNullChr;
}

// -----------------------------------------------------
template <class CharT>
inline void StringBase<CharT>::set(const StringBase& stringSrc)
{
	validate();
	if (&stringSrc != this)
	{
		if (m_data)
		{
			if (isLastReference(m_data))
				freeBytes(m_data);
		}

		m_data = stringSrc.m_data;
		if (m_data)
			addReference(m_data);
	}
	validate();
}

// -----------------------------------------------------
template <class CharT>
inline void StringBase<CharT>::set(const CharT* s)
{
	validate();
	if (!m_data || s != peek())
	{
		int len = s ? StringTraits<CharT>::length(s) : 0;
		if (len)
		{
			ensureUniqueBufferOfSize(len + 1, false, s, NULL);
		}
		else
		{
			releaseBuffer();
		}
	}
	validate();
}

// -----------------------------------------------------
template <class CharT>
inline void StringBase<CharT>::concat(const CharT* s)
{
	validate();
	int addlen = StringTraits<CharT>::length(s);
	if (addlen == 0)
		return;	// my, that was easy

	if (m_data)
	{
		ensureUniqueBufferOfSize(getLength() + addlen + 1, true, NULL, s);
	}
	else
	{
		set(s);
	}
	validate();
}

// -----------------------------------------------------
template <class CharT>
inline void StringBase<CharT>::concat(const StringBase& stringSrc)
{
	validate();
	concat(stringSrc.str());
	validate();
}

// -----------------------------------------------------
template <class CharT>
inline void StringBase<CharT>::concat(const CharT c)
{
	validate();
	/// this can probably be made more efficient, if necessary
	CharT tmp[2] = { c, 0 };
	concat(tmp);
	validate();
}

// -----------------------------------------------------
template <class CharT>
inline int StringBase<CharT>::compare(const StringBase& stringSrc) const
{
	validate();
	return StringTraits<CharT>::compare(this->str(), stringSrc.str());
}

// -----------------------------------------------------
template <class CharT>
inline int StringBase<CharT>::compare(const CharT* s) const
{
	validate();
	return StringTraits<CharT>::compare(this->str(), s);
}

// -----------------------------------------------------
template <class CharT>
inline int StringBase<CharT>::compareNoCase(const StringBase& stringSrc) const
{
	validate();
	return StringTraits<CharT>::compareNoCase(this->str(), stringSrc.str());
}

// -----------------------------------------------------
template <class CharT>
inline int StringBase<CharT>::compareNoCase(const CharT* s) const
{
	validate();
	return StringTraits<CharT>::compareNoCase(this->str(), s);
}

// -----------------------------------------------------
template <class CharT>
inline const CharT* StringBase<CharT>::find(CharT c) const
{
	return StringTraits<CharT>::find(this->str(), c);
}

// -----------------------------------------------------
template <class CharT>
inline const CharT* StringBase<CharT>::reverseFind(CharT c) const
{
	return StringTraits<CharT>::reverseFind(this->str(), c);
}

#endif // STRINGBASE_H
