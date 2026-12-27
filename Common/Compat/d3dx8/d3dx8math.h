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

// D3DX 8 math: the matrix and vector types and functions that the games use (see d3dx8.h).

#pragma once

// As in the DirectX 8 SDK, every D3DX header brings all of D3DX.
#include "d3dx8.h"

#define D3DX_PI ((FLOAT)3.141592654f)

struct D3DXVECTOR3 : public D3DVECTOR
{
	D3DXVECTOR3() {}
	D3DXVECTOR3(const D3DVECTOR &v) { x = v.x; y = v.y; z = v.z; }
	D3DXVECTOR3(FLOAT fx, FLOAT fy, FLOAT fz) { x = fx; y = fy; z = fz; }

	operator FLOAT *() { return &x; }
	operator const FLOAT *() const { return &x; }
};

struct D3DXVECTOR4
{
	D3DXVECTOR4() {}
	D3DXVECTOR4(FLOAT fx, FLOAT fy, FLOAT fz, FLOAT fw) : x(fx), y(fy), z(fz), w(fw) {}

	operator FLOAT *() { return &x; }
	operator const FLOAT *() const { return &x; }

	FLOAT x, y, z, w;
};

struct D3DXMATRIX : public D3DMATRIX
{
	D3DXMATRIX() {}
	D3DXMATRIX(FLOAT f11, FLOAT f12, FLOAT f13, FLOAT f14,
		FLOAT f21, FLOAT f22, FLOAT f23, FLOAT f24,
		FLOAT f31, FLOAT f32, FLOAT f33, FLOAT f34,
		FLOAT f41, FLOAT f42, FLOAT f43, FLOAT f44);

	FLOAT &operator()(UINT row, UINT col) { return m[row][col]; }
	FLOAT operator()(UINT row, UINT col) const { return m[row][col]; }

	operator FLOAT *() { return &_11; }
	operator const FLOAT *() const { return &_11; }

	D3DXMATRIX &operator*=(const D3DXMATRIX &other);
	D3DXMATRIX operator*(const D3DXMATRIX &other) const;
};

D3DXMATRIX *WINAPI D3DXMatrixIdentity(D3DXMATRIX *pOut);
D3DXMATRIX *WINAPI D3DXMatrixMultiply(D3DXMATRIX *pOut, const D3DXMATRIX *pM1, const D3DXMATRIX *pM2);
D3DXMATRIX *WINAPI D3DXMatrixTranspose(D3DXMATRIX *pOut, const D3DXMATRIX *pM);
D3DXMATRIX *WINAPI D3DXMatrixInverse(D3DXMATRIX *pOut, FLOAT *pDeterminant, const D3DXMATRIX *pM);
D3DXMATRIX *WINAPI D3DXMatrixScaling(D3DXMATRIX *pOut, FLOAT sx, FLOAT sy, FLOAT sz);
D3DXMATRIX *WINAPI D3DXMatrixTranslation(D3DXMATRIX *pOut, FLOAT x, FLOAT y, FLOAT z);
D3DXMATRIX *WINAPI D3DXMatrixRotationZ(D3DXMATRIX *pOut, FLOAT angle);
D3DXVECTOR4 *WINAPI D3DXVec3Transform(D3DXVECTOR4 *pOut, const D3DXVECTOR3 *pV, const D3DXMATRIX *pM);
D3DXVECTOR4 *WINAPI D3DXVec4Transform(D3DXVECTOR4 *pOut, const D3DXVECTOR4 *pV, const D3DXMATRIX *pM);
FLOAT WINAPI D3DXVec4Dot(const D3DXVECTOR4 *pV1, const D3DXVECTOR4 *pV2);
