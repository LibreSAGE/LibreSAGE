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

// The wide character of the game: UTF-16, in the strings as well as in the files and the
// network packets. On Windows that is wchar_t. Elsewhere wchar_t is wider, and it is ICU's
// UChar (RTS_ICU). The functions of the C runtime for wide strings get overloads here that
// use ICU, so that the code is the same for both.

// No include guard here: VC6 allocates registers differently in some functions when there is one
// more, and the results of the game logic change with them.
#ifndef RTS_ICU

#include <wchar.h>

typedef wchar_t WideChar;

// A literal where nothing converts L"..." to WideChar, such as the arguments of format().
#define WIDE_TEXT(text) L##text

#elif !defined(UNICODE_COMPAT_H) && defined(__cplusplus)
#define UNICODE_COMPAT_H

#include <stdarg.h>
#include <stddef.h>
#include <wchar.h>
#include <wctype.h>
#include <cstdio>	// before the macros below: it undefines the functions
#include <stdlib.h>
#include <string.h>
#include <string>
#include <vector>

// The C functions of ICU are enough. Its C++ classes include much of the standard library.
#ifndef U_SHOW_CPLUSPLUS_API
#define U_SHOW_CPLUSPLUS_API 0
#endif
#include <unicode/uchar.h>
#include <unicode/ucnv.h>
#include <unicode/ustdio.h>
#include <unicode/ustring.h>

typedef UChar WideChar;

#define WIDE_TEXT(text) u##text

// A wide literal (L"...") in UTF-16. NULL gives an empty string.
class WideLiteral
{
public:
	explicit WideLiteral(const wchar_t *text)
	{
		for (; text && *text; ++text) {
			const UChar32 c = (UChar32)*text;
			if (U_IS_BMP(c)) {
				Text += (UChar)c;
			} else {
				Text += U16_LEAD(c);
				Text += U16_TRAIL(c);
			}
		}
	}
	const UChar *str() const { return Text.c_str(); }

private:
	std::basic_string<UChar> Text;
};

// wchar.h and wctype.h
inline size_t wcslen(const UChar *s) { return (size_t)u_strlen(s); }
inline UChar *wcscpy(UChar *dst, const UChar *src) { return u_strcpy(dst, src); }
inline UChar *wcscpy(UChar *dst, const wchar_t *src) { return u_strcpy(dst, WideLiteral(src).str()); }
inline UChar *wcscat(UChar *dst, const UChar *src) { return u_strcat(dst, src); }
inline UChar *wcsncpy(UChar *dst, const UChar *src, size_t n)
{
	// fills the rest with zeros, which u_strncpy() does not
	for (size_t i = 0; i < n; ++i)
		if ((dst[i] = *src) != 0)
			++src;
	return dst;
}
inline int wcscmp(const UChar *a, const UChar *b) { return u_strcmp(a, b); }
inline int wcscmp(const UChar *a, const wchar_t *b) { return u_strcmp(a, WideLiteral(b).str()); }
inline int wcsncmp(const UChar *a, const UChar *b, size_t n) { return u_strncmp(a, b, (int32_t)n); }
inline int wcsicmp(const UChar *a, const UChar *b) { return u_strcasecmp(a, b, U_FOLD_CASE_DEFAULT); }
inline int _wcsicmp(const UChar *a, const UChar *b) { return wcsicmp(a, b); }
inline int wcsnicmp(const UChar *a, const UChar *b, size_t n) { return u_strncasecmp(a, b, (int32_t)n, U_FOLD_CASE_DEFAULT); }
inline int _wcsnicmp(const UChar *a, const UChar *b, size_t n) { return wcsnicmp(a, b, n); }
inline UChar *wcschr(const UChar *s, UChar c) { return u_strchr(s, c); }
inline UChar *wcsrchr(const UChar *s, UChar c) { return u_strrchr(s, c); }
inline UChar *wcsstr(const UChar *s, const UChar *what) { return u_strstr(s, what); }
inline UChar *wcsstr(const UChar *s, const wchar_t *what) { return u_strstr(s, WideLiteral(what).str()); }
inline UChar *wcspbrk(const UChar *s, const UChar *what) { return u_strpbrk(s, what); }
inline size_t wcsspn(const UChar *s, const UChar *what) { return (size_t)u_strspn(s, what); }
inline size_t wcscspn(const UChar *s, const UChar *what) { return (size_t)u_strcspn(s, what); }
inline int iswspace(UChar c) { return u_isUWhiteSpace(c); }
inline int iswdigit(UChar c) { return u_isdigit(c); }
inline int iswalpha(UChar c) { return u_isalpha(c); }
inline int iswalnum(UChar c) { return u_isalnum(c); }
inline int iswascii(UChar c) { return c < 128; }
inline UChar towlower(UChar c) { return (UChar)u_tolower(c); }
inline int iswspace(int c) { return u_isUWhiteSpace(c); }
inline int iswdigit(int c) { return u_isdigit(c); }
inline int iswalpha(int c) { return u_isalpha(c); }
inline int iswalnum(int c) { return u_isalnum(c); }

// UTF-8, for the numbers and the output of the C library.
inline std::string uchar_to_utf8(const UChar *text)
{
	UErrorCode error = U_ZERO_ERROR;
	int32_t length = 0;
	u_strToUTF8WithSub(NULL, 0, &length, text, -1, 0xFFFD, NULL, &error);
	std::string utf8((size_t)length, '\0');
	error = U_ZERO_ERROR;
	u_strToUTF8WithSub(&utf8[0], length, NULL, text, -1, 0xFFFD, NULL, &error);
	return utf8;
}

// The 8-bit text of the game's files, for which Windows takes the ANSI code page.
#define ANSI_ENCODING "windows-1252"

inline std::basic_string<UChar> ansi_to_uchar(const char *text, size_t length)
{
	std::basic_string<UChar> result(length, (UChar)0);
	UErrorCode error = U_ZERO_ERROR;
	UConverter *converter = ucnv_open(ANSI_ENCODING, &error);
	const int32_t size = length ? ucnv_toUChars(converter, &result[0], (int32_t)length, text, (int32_t)length, &error) : 0;
	ucnv_close(converter);
	result.resize(U_SUCCESS(error) ? (size_t)size : 0);
	return result;
}

// Characters without an equivalent become '?', and unmapped tells that there were some.
inline std::string uchar_to_ansi(const UChar *text, size_t length, bool *unmapped = NULL)
{
	std::string result(length, '\0');
	UErrorCode error = U_ZERO_ERROR;
	UConverter *converter = ucnv_open(ANSI_ENCODING, &error);
	ucnv_setSubstChars(converter, "?", 1, &error);
	const int32_t size = length ? ucnv_fromUChars(converter, &result[0], (int32_t)length, text, (int32_t)length, &error) : 0;
	ucnv_close(converter);
	result.resize(U_SUCCESS(error) ? (size_t)size : 0);
	if (unmapped) {
		const std::basic_string<UChar> back = ansi_to_uchar(result.data(), result.size());
		*unmapped = back.compare(0, back.size(), text, length) != 0;
	}
	return result;
}

inline int _wtoi(const UChar *s) { return atoi(uchar_to_utf8(s).c_str()); }

// Only for numbers: %s would store text in UTF-8.
inline int swscanf(const UChar *s, const wchar_t *format, ...)
{
	va_list args;
	va_start(args, format);
	const int count = vsscanf(uchar_to_utf8(s).c_str(), uchar_to_utf8(WideLiteral(format).str()).c_str(), args);
	va_end(args);
	return count;
}

// A format string of the Visual C++ runtime as ICU wants it. In ICU %s and %c are char and %S
// and %C are UChar. In the Visual C++ runtime %s has the characters of the format string (wide
// or not) and %S the other ones; %ls, %ws and %hs say which.
template <typename CHAR>
inline std::basic_string<UChar> icu_format(const CHAR *format, bool wide_format)
{
	std::basic_string<UChar> result;
	while (*format) {
		result += (UChar)*format;
		if (*format++ != '%')
			continue;
		while (*format && strchr("-+ #0123456789.*", (int)*format))
			result += (UChar)*format++;

		bool narrow = false, wide = false;
		if ((format[0] == 'h' || format[0] == 'l' || format[0] == 'w') && format[1] && strchr("sScC", (int)format[1])) {
			narrow = format[0] == 'h';
			wide = !narrow;
			++format;
		} else if (format[0] == 'I' && format[1] == '6' && format[2] == '4') {
			result += (UChar)'l';
			result += (UChar)'l';
			format += 3;
		}

		if (*format && strchr("sScC", (int)*format)) {
			const bool swapped = *format == 'S' || *format == 'C';
			const bool is_wide = wide || (!narrow && wide_format != swapped);
			const bool is_string = *format == 's' || *format == 'S';
			result += (UChar)(is_string ? (is_wide ? 'S' : 's') : (is_wide ? 'C' : 'c'));
			++format;
		} else if (*format) {
			result += (UChar)*format++;
		}
	}
	return result;
}

// Returns -1 if the text does not fit, as the Visual C++ runtime.
inline int _vsnwprintf(UChar *buffer, size_t count, const UChar *format, va_list args)
{
	const int length = u_vsnprintf_u(buffer, (int32_t)count, icu_format(format, true).c_str(), args);
	if (length >= 0 && (size_t)length < count)
		return length;
	if (count > 0)
		buffer[count - 1] = 0;
	return -1;
}

// The char versions: the C library takes %ls for wchar_t, but the game's strings are UChar.
inline bool has_wide_argument(const char *format)
{
	while ((format = strchr(format, '%')) != NULL) {
		++format;
		format += strspn(format, "-+ #0123456789.*");
		if (*format == 'S' || *format == 'C' || ((*format == 'l' || *format == 'w') && (format[1] == 's' || format[1] == 'c')))
			return true;
		if (*format)
			++format;
	}
	return false;
}

// Returns -1 if the text does not fit, as the Visual C++ runtime.
inline int icu_vsnprintf(char *buffer, size_t count, const char *format, va_list args)
{
	if (!has_wide_argument(format)) {
		const int written = vsnprintf(buffer, count, format, args);
		return (written >= 0 && (size_t)written < count) ? written : -1;
	}

	std::vector<UChar> text(8192);
	const int32_t length = u_vsnprintf_u(&text[0], (int32_t)text.size() - 1, icu_format(format, false).c_str(), args);
	if (length < 0)
		return -1;
	const int written = snprintf(buffer, count, "%s", uchar_to_utf8(&text[0]).c_str());
	return (written >= 0 && (size_t)written < count) ? written : -1;
}

#define _vsnprintf icu_vsnprintf
#define vsprintf(buffer, format, args) icu_vsnprintf(buffer, 0x7FFFFFFF, format, args)

#endif
