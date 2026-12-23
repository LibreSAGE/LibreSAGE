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

// Float operations the game shipped with as x87 assembly. The game logic depends on their
// exact results (replays and multiplayer stay in sync only with the same results), so every
// variant here returns what the x87 code returned, with the FPU set as the game sets it:
// round to nearest, 24-bit precision (see setFPMode).
//
//   fpu_float_to_int(float)    round to an integer as fistp did (round to nearest even);
//   fpu_double_to_int(double)  0x80000000 for NaN and values out of range
//   fpu_trunc(float)           fast_float_trunc: clears the fraction bits
//   fpu_sqrt(float)            square root, correctly rounded
//   fpu_inv_sqrt(float)        WWMath::Inv_Sqrt: integer estimate and three Newton steps
//   fpu_sin(float), fpu_cos(float)
//                              x87 fsin/fcos. No other processor has the same results:
//                              elsewhere these are sinf and cosf.
//
// Assembly remains only where Visual C++ 6.0 has no other way to the same results: rounding
// to an integer (fistp) and fsin/fcos. Newer compilers use SSE2 intrinsics on x86 and x64,
// plain C++ elsewhere.

#ifndef FPU_COMPAT_H
#define FPU_COMPAT_H

#include <math.h>
#include <string.h>

#include "compiler_compat.h"
#include "stdint_compat.h"

#if defined(_MSC_VER) && _MSC_VER < 1300
#define FPU_COMPAT_VC6
#elif defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 2) || defined(__SSE2__)
#define FPU_COMPAT_SSE2
#include <emmintrin.h>
#endif

__forceinline unsigned fpu_float_bits(float f)
{
	unsigned u;
	memcpy(&u, &f, sizeof(u));
	return u;
}

__forceinline float fpu_bits_float(unsigned u)
{
	float f;
	memcpy(&f, &u, sizeof(f));
	return f;
}

// ----------------------------------------------------------------------------
// Rounding to an integer
// ----------------------------------------------------------------------------

#if defined(FPU_COMPAT_VC6)

__forceinline int fpu_float_to_int(float f)
{
	int i;
	__asm {
		fld [f]
		fistp [i]
	}
	return i;
}

__forceinline int fpu_double_to_int(double f)
{
	int i;
	__asm fld qword ptr [f]
	__asm fistp dword ptr [i]
	return i;
}

#elif defined(FPU_COMPAT_SSE2)

__forceinline int fpu_float_to_int(float f)
{
	return _mm_cvtss_si32(_mm_set_ss(f));
}

__forceinline int fpu_double_to_int(double f)
{
	return _mm_cvtsd_si32(_mm_set_sd(f));
}

#else

__forceinline int fpu_float_to_int(float f)
{
	if (!(f >= -2147483648.0f && f < 2147483648.0f))
		return (int)0x80000000u;
	return (int)lrintf(f);
}

__forceinline int fpu_double_to_int(double f)
{
	const double r = nearbyint(f);
	if (!(r >= -2147483648.0 && r < 2147483648.0))
		return (int)0x80000000u;
	return (int)r;
}

#endif

// ----------------------------------------------------------------------------
// Truncation (code courtesy of Martin Hoffesommer)
// ----------------------------------------------------------------------------

// Keeps the integer part of the value: the exponent tells how many of the fraction bits to
// keep. As in the original, the shift count wraps around at 32, which clears all fraction
// bits of values from 2^32 up and turns NaNs into infinities.
__forceinline float fpu_trunc(float f)
{
	const unsigned bits = fpu_float_bits(f);
	const unsigned exponent = (bits >> 23) & 0xff;
	const int mask = exponent < 127 ? 0 : (int)0xff800000u >> ((exponent - 127) & 31);
	return fpu_bits_float(bits & (unsigned)mask);
}

// ----------------------------------------------------------------------------
// Square root
// ----------------------------------------------------------------------------

#if defined(FPU_COMPAT_SSE2)

__forceinline float fpu_sqrt(float f)
{
	return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(f)));
}

#else

// Rounding the square root to double, then to float, gives the correctly rounded result too.
__forceinline float fpu_sqrt(float f)
{
	return (float)sqrt((double)f);
}

#endif

// ----------------------------------------------------------------------------
// Inverse square root
// ----------------------------------------------------------------------------

// Visual C++ 6.0 has the x87 version in WWMath::Inv_Sqrt: compiled from C++, the
// intermediates it stores would lose the x87's exponent range.
#if !defined(FPU_COMPAT_VC6)

// Rounds to 24 significant bits, to nearest even, as the x87 FPU did with 24-bit precision.
// The exponent range of the double stands in for the x87's.
inline double fpu_round24(double d)
{
	uint64_t u;
	memcpy(&u, &d, sizeof(u));
	if ((u & ((uint64_t)0x7ff << 52)) == ((uint64_t)0x7ff << 52))
		return d; // infinity, NaN
	const uint64_t low = ((uint64_t)1 << 29) - 1;
	const uint64_t rest = u & low;
	u &= ~low;
	if (rest > ((uint64_t)1 << 28) || (rest == ((uint64_t)1 << 28) && (u & ((uint64_t)1 << 29))))
		u += (uint64_t)1 << 29;
	memcpy(&d, &u, sizeof(d));
	return d;
}

// Estimate from the bits of the value, then three Newton steps. Not 1/sqrt: the results differ.
inline float fpu_inv_sqrt(float a)
{
	const unsigned bits = fpu_float_bits(a);
	const unsigned y0_bits = bits - 0x800000u; // a / 2
	const unsigned x_bits = (0xbe6eb508u - bits) >> 1;

	// Positive values up to 2^125: no intermediate leaves the range of a float.
	if (bits < 0x7e000000u) {
		const float y0 = fpu_bits_float(y0_bits);
		float x = fpu_bits_float(x_bits);
		float y = (x * x) * y0;

		float r = 1.5f - y;
		y = (y * r) * r;
		x = x * r;

		r = 1.5f - y;
		y = (y * r) * r;
		x = x * r;

		r = 1.5f - y;
		return x * r;
	}

	// The same in doubles, each result rounded to 24 bits. Products of two 24-bit values are
	// exact in a double, so every step is rounded once, as on the x87.
	const double y0 = fpu_bits_float(y0_bits);
	double x = fpu_bits_float(x_bits);
	double y = fpu_round24(fpu_round24(x * x) * y0);

	double r = fpu_round24(1.5 - y);
	y = fpu_round24(fpu_round24(y * r) * r);
	x = fpu_round24(x * r);

	r = fpu_round24(1.5 - y);
	y = fpu_round24(fpu_round24(y * r) * r);
	x = fpu_round24(x * r);

	r = fpu_round24(1.5 - y);
	return (float)fpu_round24(x * r);
}

#endif

// ----------------------------------------------------------------------------
// Sine and cosine
// ----------------------------------------------------------------------------

#if defined(_MSC_VER) && defined(_M_IX86)

__forceinline float fpu_sin(float f)
{
	float r;
	__asm {
		fld [f]
		fsin
		fstp [r]
	}
	return r;
}

__forceinline float fpu_cos(float f)
{
	float r;
	__asm {
		fld [f]
		fcos
		fstp [r]
	}
	return r;
}

#else

__forceinline float fpu_sin(float f)
{
	return sinf(f);
}

__forceinline float fpu_cos(float f)
{
	return cosf(f);
}

#endif

#endif // FPU_COMPAT_H
