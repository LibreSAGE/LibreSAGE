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

// The D3DX 8 functions of d3dx8.h, on top of Direct3D 8 alone.

#include "d3dx8.h"

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include <new>
#include <vector>

// ---------------------------------------------------------------------------------------
// Math

D3DXMATRIX::D3DXMATRIX(FLOAT f11, FLOAT f12, FLOAT f13, FLOAT f14,
	FLOAT f21, FLOAT f22, FLOAT f23, FLOAT f24,
	FLOAT f31, FLOAT f32, FLOAT f33, FLOAT f34,
	FLOAT f41, FLOAT f42, FLOAT f43, FLOAT f44)
{
	_11 = f11; _12 = f12; _13 = f13; _14 = f14;
	_21 = f21; _22 = f22; _23 = f23; _24 = f24;
	_31 = f31; _32 = f32; _33 = f33; _34 = f34;
	_41 = f41; _42 = f42; _43 = f43; _44 = f44;
}

D3DXMATRIX &D3DXMATRIX::operator*=(const D3DXMATRIX &other)
{
	D3DXMatrixMultiply(this, this, &other);
	return *this;
}

D3DXMATRIX D3DXMATRIX::operator*(const D3DXMATRIX &other) const
{
	D3DXMATRIX result;
	D3DXMatrixMultiply(&result, this, &other);
	return result;
}

D3DXMATRIX *WINAPI D3DXMatrixIdentity(D3DXMATRIX *pOut)
{
	for (int r = 0; r < 4; ++r)
		for (int c = 0; c < 4; ++c)
			pOut->m[r][c] = (r == c) ? 1.0f : 0.0f;
	return pOut;
}

D3DXMATRIX *WINAPI D3DXMatrixMultiply(D3DXMATRIX *pOut, const D3DXMATRIX *pM1, const D3DXMATRIX *pM2)
{
	D3DXMATRIX result;	// pOut may be pM1 or pM2
	for (int r = 0; r < 4; ++r)
		for (int c = 0; c < 4; ++c)
			result.m[r][c] = pM1->m[r][0] * pM2->m[0][c] + pM1->m[r][1] * pM2->m[1][c]
				+ pM1->m[r][2] * pM2->m[2][c] + pM1->m[r][3] * pM2->m[3][c];
	*pOut = result;
	return pOut;
}

D3DXMATRIX *WINAPI D3DXMatrixTranspose(D3DXMATRIX *pOut, const D3DXMATRIX *pM)
{
	D3DXMATRIX result;
	for (int r = 0; r < 4; ++r)
		for (int c = 0; c < 4; ++c)
			result.m[r][c] = pM->m[c][r];
	*pOut = result;
	return pOut;
}

// Inverse by cofactors; NULL if the matrix is singular, as D3DX does.
D3DXMATRIX *WINAPI D3DXMatrixInverse(D3DXMATRIX *pOut, FLOAT *pDeterminant, const D3DXMATRIX *pM)
{
	const float *a = &pM->_11;
	float inv[16];

	inv[0] = a[5] * a[10] * a[15] - a[5] * a[11] * a[14] - a[9] * a[6] * a[15] + a[9] * a[7] * a[14] + a[13] * a[6] * a[11] - a[13] * a[7] * a[10];
	inv[4] = -a[4] * a[10] * a[15] + a[4] * a[11] * a[14] + a[8] * a[6] * a[15] - a[8] * a[7] * a[14] - a[12] * a[6] * a[11] + a[12] * a[7] * a[10];
	inv[8] = a[4] * a[9] * a[15] - a[4] * a[11] * a[13] - a[8] * a[5] * a[15] + a[8] * a[7] * a[13] + a[12] * a[5] * a[11] - a[12] * a[7] * a[9];
	inv[12] = -a[4] * a[9] * a[14] + a[4] * a[10] * a[13] + a[8] * a[5] * a[14] - a[8] * a[6] * a[13] - a[12] * a[5] * a[10] + a[12] * a[6] * a[9];
	inv[1] = -a[1] * a[10] * a[15] + a[1] * a[11] * a[14] + a[9] * a[2] * a[15] - a[9] * a[3] * a[14] - a[13] * a[2] * a[11] + a[13] * a[3] * a[10];
	inv[5] = a[0] * a[10] * a[15] - a[0] * a[11] * a[14] - a[8] * a[2] * a[15] + a[8] * a[3] * a[14] + a[12] * a[2] * a[11] - a[12] * a[3] * a[10];
	inv[9] = -a[0] * a[9] * a[15] + a[0] * a[11] * a[13] + a[8] * a[1] * a[15] - a[8] * a[3] * a[13] - a[12] * a[1] * a[11] + a[12] * a[3] * a[9];
	inv[13] = a[0] * a[9] * a[14] - a[0] * a[10] * a[13] - a[8] * a[1] * a[14] + a[8] * a[2] * a[13] + a[12] * a[1] * a[10] - a[12] * a[2] * a[9];
	inv[2] = a[1] * a[6] * a[15] - a[1] * a[7] * a[14] - a[5] * a[2] * a[15] + a[5] * a[3] * a[14] + a[13] * a[2] * a[7] - a[13] * a[3] * a[6];
	inv[6] = -a[0] * a[6] * a[15] + a[0] * a[7] * a[14] + a[4] * a[2] * a[15] - a[4] * a[3] * a[14] - a[12] * a[2] * a[7] + a[12] * a[3] * a[6];
	inv[10] = a[0] * a[5] * a[15] - a[0] * a[7] * a[13] - a[4] * a[1] * a[15] + a[4] * a[3] * a[13] + a[12] * a[1] * a[7] - a[12] * a[3] * a[5];
	inv[14] = -a[0] * a[5] * a[14] + a[0] * a[6] * a[13] + a[4] * a[1] * a[14] - a[4] * a[2] * a[13] - a[12] * a[1] * a[6] + a[12] * a[2] * a[5];
	inv[3] = -a[1] * a[6] * a[11] + a[1] * a[7] * a[10] + a[5] * a[2] * a[11] - a[5] * a[3] * a[10] - a[9] * a[2] * a[7] + a[9] * a[3] * a[6];
	inv[7] = a[0] * a[6] * a[11] - a[0] * a[7] * a[10] - a[4] * a[2] * a[11] + a[4] * a[3] * a[10] + a[8] * a[2] * a[7] - a[8] * a[3] * a[6];
	inv[11] = -a[0] * a[5] * a[11] + a[0] * a[7] * a[9] + a[4] * a[1] * a[11] - a[4] * a[3] * a[9] - a[8] * a[1] * a[7] + a[8] * a[3] * a[5];
	inv[15] = a[0] * a[5] * a[10] - a[0] * a[6] * a[9] - a[4] * a[1] * a[10] + a[4] * a[2] * a[9] + a[8] * a[1] * a[6] - a[8] * a[2] * a[5];

	float det = a[0] * inv[0] + a[1] * inv[4] + a[2] * inv[8] + a[3] * inv[12];
	if (pDeterminant)
		*pDeterminant = det;
	if (det == 0.0f)
		return NULL;

	float scale = 1.0f / det;
	float *out = &pOut->_11;
	for (int i = 0; i < 16; ++i)
		out[i] = inv[i] * scale;
	return pOut;
}

D3DXMATRIX *WINAPI D3DXMatrixScaling(D3DXMATRIX *pOut, FLOAT sx, FLOAT sy, FLOAT sz)
{
	D3DXMatrixIdentity(pOut);
	pOut->_11 = sx;
	pOut->_22 = sy;
	pOut->_33 = sz;
	return pOut;
}

D3DXMATRIX *WINAPI D3DXMatrixTranslation(D3DXMATRIX *pOut, FLOAT x, FLOAT y, FLOAT z)
{
	D3DXMatrixIdentity(pOut);
	pOut->_41 = x;
	pOut->_42 = y;
	pOut->_43 = z;
	return pOut;
}

D3DXMATRIX *WINAPI D3DXMatrixRotationZ(D3DXMATRIX *pOut, FLOAT angle)
{
	float s = sinf(angle);
	float c = cosf(angle);
	D3DXMatrixIdentity(pOut);
	pOut->_11 = c;
	pOut->_12 = s;
	pOut->_21 = -s;
	pOut->_22 = c;
	return pOut;
}

// Row vector times matrix, with w = 1.
D3DXVECTOR4 *WINAPI D3DXVec3Transform(D3DXVECTOR4 *pOut, const D3DXVECTOR3 *pV, const D3DXMATRIX *pM)
{
	D3DXVECTOR4 v(pV->x, pV->y, pV->z, 1.0f);
	return D3DXVec4Transform(pOut, &v, pM);
}

D3DXVECTOR4 *WINAPI D3DXVec4Transform(D3DXVECTOR4 *pOut, const D3DXVECTOR4 *pV, const D3DXMATRIX *pM)
{
	D3DXVECTOR4 v = *pV;	// pOut may be pV
	pOut->x = v.x * pM->_11 + v.y * pM->_21 + v.z * pM->_31 + v.w * pM->_41;
	pOut->y = v.x * pM->_12 + v.y * pM->_22 + v.z * pM->_32 + v.w * pM->_42;
	pOut->z = v.x * pM->_13 + v.y * pM->_23 + v.z * pM->_33 + v.w * pM->_43;
	pOut->w = v.x * pM->_14 + v.y * pM->_24 + v.z * pM->_34 + v.w * pM->_44;
	return pOut;
}

FLOAT WINAPI D3DXVec4Dot(const D3DXVECTOR4 *pV1, const D3DXVECTOR4 *pV2)
{
	return pV1->x * pV2->x + pV1->y * pV2->y + pV1->z * pV2->z + pV1->w * pV2->w;
}

// ---------------------------------------------------------------------------------------
// Core

namespace {

class Buffer : public ID3DXBuffer
{
public:
	explicit Buffer(DWORD size) : RefCount(1), Data(size) {}
	virtual ~Buffer() {}

	HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void **ppvObject)
	{
		if (!ppvObject)
			return E_POINTER;
		*ppvObject = NULL;
		return E_NOINTERFACE;
	}
	ULONG STDMETHODCALLTYPE AddRef() { return ++RefCount; }
	ULONG STDMETHODCALLTYPE Release()
	{
		ULONG count = --RefCount;
		if (count == 0)
			delete this;
		return count;
	}
	LPVOID STDMETHODCALLTYPE GetBufferPointer() { return Data.empty() ? NULL : &Data[0]; }
	DWORD STDMETHODCALLTYPE GetBufferSize() { return (DWORD)Data.size(); }

private:
	ULONG RefCount;
	std::vector<unsigned char> Data;
};

void Clear_Buffers(LPD3DXBUFFER *a, LPD3DXBUFFER *b, LPD3DXBUFFER *c)
{
	if (a) *a = NULL;
	if (b) *b = NULL;
	if (c) *c = NULL;
}

} // namespace

HRESULT WINAPI D3DXCreateBuffer(DWORD NumBytes, LPD3DXBUFFER *ppBuffer)
{
	if (!ppBuffer)
		return D3DERR_INVALIDCALL;
	*ppBuffer = new (std::nothrow) Buffer(NumBytes);
	return *ppBuffer ? D3D_OK : E_OUTOFMEMORY;
}

HRESULT WINAPI D3DXAssembleShader(LPCVOID pSrcData, UINT SrcDataLen, DWORD Flags,
	LPD3DXBUFFER *ppConstants, LPD3DXBUFFER *ppCompiledShader, LPD3DXBUFFER *ppCompilationErrors)
{
	Clear_Buffers(ppConstants, ppCompiledShader, ppCompilationErrors);
	return E_NOTIMPL;
}

HRESULT WINAPI D3DXAssembleShaderFromFileA(LPCSTR pSrcFile, DWORD Flags,
	LPD3DXBUFFER *ppConstants, LPD3DXBUFFER *ppCompiledShader, LPD3DXBUFFER *ppCompilationErrors)
{
	Clear_Buffers(ppConstants, ppCompiledShader, ppCompilationErrors);
	return E_NOTIMPL;
}

UINT WINAPI D3DXGetFVFVertexSize(DWORD FVF)
{
	UINT size = 0;
	switch (FVF & D3DFVF_POSITION_MASK) {
		case D3DFVF_XYZ: size = 3 * sizeof(FLOAT); break;
		case D3DFVF_XYZRHW: size = 4 * sizeof(FLOAT); break;
		case D3DFVF_XYZB1: size = 4 * sizeof(FLOAT); break;
		case D3DFVF_XYZB2: size = 5 * sizeof(FLOAT); break;
		case D3DFVF_XYZB3: size = 6 * sizeof(FLOAT); break;
		case D3DFVF_XYZB4: size = 7 * sizeof(FLOAT); break;
		case D3DFVF_XYZB5: size = 8 * sizeof(FLOAT); break;
	}
	if (FVF & D3DFVF_NORMAL) size += 3 * sizeof(FLOAT);
	if (FVF & D3DFVF_PSIZE) size += sizeof(FLOAT);
	if (FVF & D3DFVF_DIFFUSE) size += sizeof(DWORD);
	if (FVF & D3DFVF_SPECULAR) size += sizeof(DWORD);

	// Two bits per texture coordinate set: 0 = 2 floats, 1 = 3, 2 = 4, 3 = 1.
	static const UINT coordinate_count[4] = { 2, 3, 4, 1 };
	UINT sets = (FVF & D3DFVF_TEXCOUNT_MASK) >> D3DFVF_TEXCOUNT_SHIFT;
	for (UINT i = 0; i < sets; ++i)
		size += coordinate_count[(FVF >> (16 + 2 * i)) & 3] * sizeof(FLOAT);
	return size;
}

HRESULT WINAPI D3DXGetErrorStringA(HRESULT hr, LPSTR pBuffer, UINT BufferLen)
{
	if (!pBuffer || BufferLen == 0)
		return D3DERR_INVALIDCALL;
	snprintf(pBuffer, BufferLen, "Direct3D error 0x%08X", (unsigned)hr);
	return D3D_OK;
}

// ---------------------------------------------------------------------------------------
// Textures

namespace {

bool Is_Compressed(D3DFORMAT format)
{
	return format == D3DFMT_DXT1 || format == D3DFMT_DXT2 || format == D3DFMT_DXT3
		|| format == D3DFMT_DXT4 || format == D3DFMT_DXT5;
}

// Bytes per pixel of the uncompressed formats that the conversion handles; 0 otherwise.
UINT Pixel_Size(D3DFORMAT format)
{
	switch (format) {
		case D3DFMT_A8R8G8B8: case D3DFMT_X8R8G8B8: return 4;
		case D3DFMT_R8G8B8: return 3;
		case D3DFMT_R5G6B5: case D3DFMT_X1R5G5B5: case D3DFMT_A1R5G5B5: case D3DFMT_A4R4G4B4:
		case D3DFMT_X4R4G4B4: case D3DFMT_A8L8: case D3DFMT_A8R3G3B2: return 2;
		case D3DFMT_A8: case D3DFMT_L8: case D3DFMT_P8: case D3DFMT_R3G3B2: case D3DFMT_A4L4: return 1;
		default: return 0;
	}
}

// Expands an n-bit channel to 8 bits.
inline uint32_t Expand(uint32_t value, int bits)
{
	switch (bits) {
		case 1: return value ? 255 : 0;
		case 2: return value * 85;
		case 3: return (value << 5) | (value << 2) | (value >> 1);
		case 4: return value * 17;
		case 5: return (value << 3) | (value >> 2);
		case 6: return (value << 2) | (value >> 4);
		default: return value;
	}
}

// Reads one pixel as A8R8G8B8.
uint32_t Read_Pixel(const unsigned char *p, D3DFORMAT format, const PALETTEENTRY *palette)
{
	uint32_t v;
	switch (format) {
		case D3DFMT_A8R8G8B8: memcpy(&v, p, 4); return v;
		case D3DFMT_X8R8G8B8: memcpy(&v, p, 4); return v | 0xff000000u;
		case D3DFMT_R8G8B8: return 0xff000000u | (p[2] << 16) | (p[1] << 8) | p[0];
		case D3DFMT_R5G6B5:
			v = p[0] | (p[1] << 8);
			return 0xff000000u | (Expand((v >> 11) & 31, 5) << 16) | (Expand((v >> 5) & 63, 6) << 8) | Expand(v & 31, 5);
		case D3DFMT_X1R5G5B5: case D3DFMT_A1R5G5B5:
			v = p[0] | (p[1] << 8);
			return ((format == D3DFMT_X1R5G5B5 || (v & 0x8000)) ? 0xff000000u : 0)
				| (Expand((v >> 10) & 31, 5) << 16) | (Expand((v >> 5) & 31, 5) << 8) | Expand(v & 31, 5);
		case D3DFMT_A4R4G4B4: case D3DFMT_X4R4G4B4:
			v = p[0] | (p[1] << 8);
			return ((format == D3DFMT_X4R4G4B4 ? 255u : Expand(v >> 12, 4)) << 24)
				| (Expand((v >> 8) & 15, 4) << 16) | (Expand((v >> 4) & 15, 4) << 8) | Expand(v & 15, 4);
		case D3DFMT_A8R3G3B2:
			v = p[0] | (p[1] << 8);
			return (uint32_t(p[1]) << 24) | (Expand((v >> 5) & 7, 3) << 16) | (Expand((v >> 2) & 7, 3) << 8) | Expand(v & 3, 2);
		case D3DFMT_R3G3B2:
			return 0xff000000u | (Expand(p[0] >> 5, 3) << 16) | (Expand((p[0] >> 2) & 7, 3) << 8) | Expand(p[0] & 3, 2);
		case D3DFMT_A8: return uint32_t(p[0]) << 24;
		case D3DFMT_L8: return 0xff000000u | (p[0] << 16) | (p[0] << 8) | p[0];
		case D3DFMT_A8L8: return (uint32_t(p[1]) << 24) | (p[0] << 16) | (p[0] << 8) | p[0];
		case D3DFMT_A4L4:
			v = Expand(p[0] & 15, 4);
			return (Expand(p[0] >> 4, 4) << 24) | (v << 16) | (v << 8) | v;
		case D3DFMT_P8:
			if (!palette) return 0xff000000u | (p[0] << 16) | (p[0] << 8) | p[0];
			{
				const PALETTEENTRY &e = palette[p[0]];
				return (uint32_t(e.peFlags) << 24) | (e.peRed << 16) | (e.peGreen << 8) | e.peBlue;
			}
		default: return 0;
	}
}

// Writes an A8R8G8B8 pixel in the format.
void Write_Pixel(unsigned char *p, D3DFORMAT format, uint32_t c)
{
	uint32_t a = c >> 24, r = (c >> 16) & 255, g = (c >> 8) & 255, b = c & 255;
	uint32_t v;
	switch (format) {
		case D3DFMT_A8R8G8B8: case D3DFMT_X8R8G8B8: memcpy(p, &c, 4); break;
		case D3DFMT_R8G8B8: p[0] = (unsigned char)b; p[1] = (unsigned char)g; p[2] = (unsigned char)r; break;
		case D3DFMT_R5G6B5: v = ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3); p[0] = (unsigned char)v; p[1] = (unsigned char)(v >> 8); break;
		case D3DFMT_X1R5G5B5: case D3DFMT_A1R5G5B5:
			v = ((a >= 128) ? 0x8000 : 0) | ((r >> 3) << 10) | ((g >> 3) << 5) | (b >> 3);
			if (format == D3DFMT_X1R5G5B5) v |= 0x8000;
			p[0] = (unsigned char)v; p[1] = (unsigned char)(v >> 8); break;
		case D3DFMT_A4R4G4B4: case D3DFMT_X4R4G4B4:
			v = ((a >> 4) << 12) | ((r >> 4) << 8) | ((g >> 4) << 4) | (b >> 4);
			if (format == D3DFMT_X4R4G4B4) v |= 0xf000;
			p[0] = (unsigned char)v; p[1] = (unsigned char)(v >> 8); break;
		case D3DFMT_A8R3G3B2: p[0] = (unsigned char)(((r >> 5) << 5) | ((g >> 5) << 2) | (b >> 6)); p[1] = (unsigned char)a; break;
		case D3DFMT_R3G3B2: p[0] = (unsigned char)(((r >> 5) << 5) | ((g >> 5) << 2) | (b >> 6)); break;
		case D3DFMT_A8: p[0] = (unsigned char)a; break;
		case D3DFMT_L8: p[0] = (unsigned char)((r * 77 + g * 150 + b * 29) >> 8); break;
		case D3DFMT_A8L8: p[0] = (unsigned char)((r * 77 + g * 150 + b * 29) >> 8); p[1] = (unsigned char)a; break;
		case D3DFMT_A4L4: p[0] = (unsigned char)(((a >> 4) << 4) | (((r * 77 + g * 150 + b * 29) >> 8) >> 4)); break;
		default: break;
	}
}

// An image in A8R8G8B8.
struct Image
{
	UINT Width, Height;
	std::vector<uint32_t> Pixels;
};

bool Read_Image(Image &image, const unsigned char *bits, INT pitch, D3DFORMAT format,
	const PALETTEENTRY *palette, UINT width, UINT height)
{
	UINT size = Pixel_Size(format);
	if (size == 0)
		return false;
	image.Width = width;
	image.Height = height;
	image.Pixels.resize(width * height);
	for (UINT y = 0; y < height; ++y) {
		const unsigned char *row = bits + y * pitch;
		for (UINT x = 0; x < width; ++x)
			image.Pixels[y * width + x] = Read_Pixel(row + x * size, format, palette);
	}
	return true;
}

bool Write_Image(const Image &image, unsigned char *bits, INT pitch, D3DFORMAT format)
{
	UINT size = Pixel_Size(format);
	if (size == 0 || format == D3DFMT_P8)
		return false;
	for (UINT y = 0; y < image.Height; ++y) {
		unsigned char *row = bits + y * pitch;
		for (UINT x = 0; x < image.Width; ++x)
			Write_Pixel(row + x * size, format, image.Pixels[y * image.Width + x]);
	}
	return true;
}

// Scales the image: point sampling for D3DX_FILTER_POINT and D3DX_FILTER_NONE, otherwise the
// average of the source pixels that the destination pixel covers (a box filter).
void Scale_Image(const Image &src, Image &dst, UINT width, UINT height, DWORD filter)
{
	dst.Width = width;
	dst.Height = height;
	dst.Pixels.resize(width * height);
	DWORD kind = filter & 0xffff;
	for (UINT y = 0; y < height; ++y) {
		UINT y0 = y * src.Height / height;
		UINT y1 = (y + 1) * src.Height / height;
		if (y1 <= y0) y1 = y0 + 1;
		for (UINT x = 0; x < width; ++x) {
			UINT x0 = x * src.Width / width;
			UINT x1 = (x + 1) * src.Width / width;
			if (x1 <= x0) x1 = x0 + 1;
			if (kind == D3DX_FILTER_NONE || kind == D3DX_FILTER_POINT || (x1 - x0 == 1 && y1 - y0 == 1)) {
				dst.Pixels[y * width + x] = src.Pixels[y0 * src.Width + x0];
				continue;
			}
			uint32_t sum[4] = { 0, 0, 0, 0 };
			for (UINT sy = y0; sy < y1; ++sy)
				for (UINT sx = x0; sx < x1; ++sx) {
					uint32_t c = src.Pixels[sy * src.Width + sx];
					sum[0] += c >> 24; sum[1] += (c >> 16) & 255; sum[2] += (c >> 8) & 255; sum[3] += c & 255;
				}
			uint32_t n = (x1 - x0) * (y1 - y0);
			dst.Pixels[y * width + x] = (((sum[0] + n / 2) / n) << 24) | (((sum[1] + n / 2) / n) << 16)
				| (((sum[2] + n / 2) / n) << 8) | ((sum[3] + n / 2) / n);
		}
	}
}

// Copies between two locked surfaces of the same compressed format and size (whole blocks).
void Copy_Blocks(const D3DLOCKED_RECT &src, const D3DLOCKED_RECT &dst, D3DFORMAT format, UINT width, UINT height)
{
	UINT block_bytes = (format == D3DFMT_DXT1) ? 8 : 16;
	UINT row_bytes = ((width + 3) / 4) * block_bytes;
	UINT rows = (height + 3) / 4;
	for (UINT y = 0; y < rows; ++y)
		memcpy((unsigned char *)dst.pBits + y * dst.Pitch, (const unsigned char *)src.pBits + y * src.Pitch, row_bytes);
}

HRESULT Load_Surface(LPDIRECT3DSURFACE8 dst_surface, const PALETTEENTRY *dst_palette, const RECT *dst_rect,
	LPDIRECT3DSURFACE8 src_surface, const PALETTEENTRY *src_palette, const RECT *src_rect,
	DWORD filter, D3DCOLOR color_key)
{
	if (!dst_surface || !src_surface)
		return D3DERR_INVALIDCALL;

	D3DSURFACE_DESC src_desc, dst_desc;
	if (FAILED(src_surface->GetDesc(&src_desc)) || FAILED(dst_surface->GetDesc(&dst_desc)))
		return D3DERR_INVALIDCALL;

	RECT s = { 0, 0, (LONG)src_desc.Width, (LONG)src_desc.Height };
	RECT d = { 0, 0, (LONG)dst_desc.Width, (LONG)dst_desc.Height };
	if (src_rect) s = *src_rect;
	if (dst_rect) d = *dst_rect;
	UINT sw = s.right - s.left, sh = s.bottom - s.top;
	UINT dw = d.right - d.left, dh = d.bottom - d.top;
	if (sw == 0 || sh == 0 || dw == 0 || dh == 0)
		return D3DERR_INVALIDCALL;

	D3DLOCKED_RECT src_lock, dst_lock;
	if (FAILED(src_surface->LockRect(&src_lock, src_rect, D3DLOCK_READONLY)))
		return D3DERR_INVALIDCALL;
	if (FAILED(dst_surface->LockRect(&dst_lock, dst_rect, 0))) {
		src_surface->UnlockRect();
		return D3DERR_INVALIDCALL;
	}

	HRESULT result = D3D_OK;
	if (Is_Compressed(src_desc.Format) || Is_Compressed(dst_desc.Format)) {
		// Compressed data is only copied, not converted.
		if (src_desc.Format == dst_desc.Format && sw == dw && sh == dh)
			Copy_Blocks(src_lock, dst_lock, src_desc.Format, sw, sh);
		else
			result = D3DERR_INVALIDCALL;
	} else {
		Image src, scaled;
		if (!Read_Image(src, (const unsigned char *)src_lock.pBits, src_lock.Pitch, src_desc.Format, src_palette, sw, sh)) {
			result = D3DERR_INVALIDCALL;
		} else {
			if (color_key != 0) {
				// Pixels of the key color become transparent black.
				for (size_t i = 0; i < src.Pixels.size(); ++i)
					if (src.Pixels[i] == color_key)
						src.Pixels[i] = 0;
			}
			const Image *out = &src;
			if (sw != dw || sh != dh) {
				Scale_Image(src, scaled, dw, dh, filter);
				out = &scaled;
			}
			if (!Write_Image(*out, (unsigned char *)dst_lock.pBits, dst_lock.Pitch, dst_desc.Format))
				result = D3DERR_INVALIDCALL;
		}
	}

	dst_surface->UnlockRect();
	src_surface->UnlockRect();
	return result;
}

UINT Default_Size(UINT size)
{
	return (size == 0 || size == D3DX_DEFAULT) ? 256 : size;
}

UINT Default_Levels(UINT levels)
{
	return (levels == D3DX_DEFAULT) ? 0 : levels;
}

} // namespace

HRESULT WINAPI D3DXCreateTexture(LPDIRECT3DDEVICE8 pDevice, UINT Width, UINT Height,
	UINT MipLevels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, LPDIRECT3DTEXTURE8 *ppTexture)
{
	if (!pDevice || !ppTexture)
		return D3DERR_INVALIDCALL;
	return pDevice->CreateTexture(Default_Size(Width), Default_Size(Height), Default_Levels(MipLevels),
		Usage, Format, Pool, ppTexture);
}

HRESULT WINAPI D3DXCreateCubeTexture(LPDIRECT3DDEVICE8 pDevice, UINT Size, UINT MipLevels,
	DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, LPDIRECT3DCUBETEXTURE8 *ppCubeTexture)
{
	if (!pDevice || !ppCubeTexture)
		return D3DERR_INVALIDCALL;
	return pDevice->CreateCubeTexture(Default_Size(Size), Default_Levels(MipLevels), Usage, Format, Pool, ppCubeTexture);
}

HRESULT WINAPI D3DXCreateVolumeTexture(LPDIRECT3DDEVICE8 pDevice, UINT Width, UINT Height,
	UINT Depth, UINT MipLevels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool,
	LPDIRECT3DVOLUMETEXTURE8 *ppVolumeTexture)
{
	if (!pDevice || !ppVolumeTexture)
		return D3DERR_INVALIDCALL;
	return pDevice->CreateVolumeTexture(Default_Size(Width), Default_Size(Height), Default_Size(Depth),
		Default_Levels(MipLevels), Usage, Format, Pool, ppVolumeTexture);
}

HRESULT WINAPI D3DXFilterTexture(LPDIRECT3DBASETEXTURE8 pBaseTexture, const PALETTEENTRY *pPalette,
	UINT SrcLevel, DWORD Filter)
{
	if (!pBaseTexture)
		return D3DERR_INVALIDCALL;
	if (pBaseTexture->GetType() != D3DRTYPE_TEXTURE)
		return D3D_OK;	// the games filter only 2D textures

	LPDIRECT3DTEXTURE8 texture = (LPDIRECT3DTEXTURE8)pBaseTexture;
	if (SrcLevel == D3DX_DEFAULT)
		SrcLevel = 0;
	if (Filter == D3DX_DEFAULT)
		Filter = D3DX_FILTER_BOX;
	UINT levels = texture->GetLevelCount();
	for (UINT level = SrcLevel + 1; level < levels; ++level) {
		LPDIRECT3DSURFACE8 src = NULL, dst = NULL;
		texture->GetSurfaceLevel(level - 1, &src);
		texture->GetSurfaceLevel(level, &dst);
		HRESULT result = (src && dst) ? Load_Surface(dst, pPalette, NULL, src, pPalette, NULL, Filter, 0) : D3DERR_INVALIDCALL;
		if (src) src->Release();
		if (dst) dst->Release();
		if (FAILED(result)) {
			// Compressed levels cannot be filtered here; they keep what they have.
			D3DSURFACE_DESC desc;
			if (SUCCEEDED(texture->GetLevelDesc(level, &desc)) && Is_Compressed(desc.Format))
				return D3D_OK;
			return result;
		}
	}
	return D3D_OK;
}

HRESULT WINAPI D3DXLoadSurfaceFromSurface(LPDIRECT3DSURFACE8 pDestSurface,
	const PALETTEENTRY *pDestPalette, const RECT *pDestRect, LPDIRECT3DSURFACE8 pSrcSurface,
	const PALETTEENTRY *pSrcPalette, const RECT *pSrcRect, DWORD Filter, D3DCOLOR ColorKey)
{
	if (Filter == D3DX_DEFAULT)
		Filter = D3DX_FILTER_BOX;
	return Load_Surface(pDestSurface, pDestPalette, pDestRect, pSrcSurface, pSrcPalette, pSrcRect, Filter, ColorKey);
}

HRESULT WINAPI D3DXLoadSurfaceFromFileA(LPDIRECT3DSURFACE8 pDestSurface,
	const PALETTEENTRY *pDestPalette, const RECT *pDestRect, LPCSTR pSrcFile,
	const RECT *pSrcRect, DWORD Filter, D3DCOLOR ColorKey, D3DXIMAGE_INFO *pSrcInfo)
{
	return E_NOTIMPL;
}

HRESULT WINAPI D3DXCreateTextureFromFileExA(LPDIRECT3DDEVICE8 pDevice, LPCSTR pSrcFile,
	UINT Width, UINT Height, UINT MipLevels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool,
	DWORD Filter, DWORD MipFilter, D3DCOLOR ColorKey, D3DXIMAGE_INFO *pSrcInfo,
	PALETTEENTRY *pPalette, LPDIRECT3DTEXTURE8 *ppTexture)
{
	if (ppTexture)
		*ppTexture = NULL;
	return E_NOTIMPL;
}
