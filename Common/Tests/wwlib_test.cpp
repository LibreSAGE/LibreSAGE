/*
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

// WWLib and WWMath: the results that must not depend on the platform (32 or 64 bits,
// Windows or Unix), with the values of the 32-bit Windows build.

#include <gtest/gtest.h>

#include "always.h"
#include "bittype.h"
#include "blowfish.h"
#include "crc.h"
#include "matrix3d.h"
#include "mutex.h"
#include "random.h"
#include "realcrc.h"
#include "sha.h"
#include "systimer.h"
#include "thread.h"
#include "wwmath.h"
#include "wwstring.h"

#include <string.h>

TEST(BitType, Sizes)
{
	EXPECT_EQ(sizeof(uint8), 1u);
	EXPECT_EQ(sizeof(uint16), 2u);
	EXPECT_EQ(sizeof(uint32), 4u);
	EXPECT_EQ(sizeof(sint32), 4u);
	EXPECT_EQ(sizeof(DWORD), 4u);
	EXPECT_EQ(sizeof(ULONG), 4u);
}

static std::string Hex(const unsigned char *data, int length)
{
	static const char digits[] = "0123456789abcdef";
	std::string text;
	for (int i = 0; i < length; ++i) {
		text += digits[data[i] >> 4];
		text += digits[data[i] & 15];
	}
	return text;
}

TEST(SHA, StandardTestVectors)
{
	unsigned char digest[20];

	SHAEngine abc;
	abc.Hash("abc", 3);
	ASSERT_EQ(abc.Result(digest), 20);
	EXPECT_EQ(Hex(digest, 20), "a9993e364706816aba3e25717850c26c9cd0d89d");

	// More than one block.
	const char *text = "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq";
	SHAEngine two_blocks;
	two_blocks.Hash(text, (sint32)strlen(text));
	ASSERT_EQ(two_blocks.Result(digest), 20);
	EXPECT_EQ(Hex(digest, 20), "84983e441c3bd26ebaae4aa1f95129e5e54670f1");
}

TEST(CRC, RealCRC)
{
	const char *text = "123456789";
	// The standard CRC-32 check value.
	EXPECT_EQ(CRC_Memory((const unsigned char *)text, 9), 0xCBF43926u);
	EXPECT_EQ(CRC_String(text), 0xCBF43926u);
	EXPECT_EQ(CRC_Stringi("ABCdef"), CRC_Stringi("abcDEF"));
}

TEST(CRC, CRCEngine)
{
	const char *text = "The quick brown fox jumps over the lazy dog";
	CRCEngine crc;
	EXPECT_EQ((uint32)crc(text, (int)strlen(text)), 662991146u);
}

TEST(Blowfish, EncryptDecrypt)
{
	const char key[] = "abcdefghijklmnopqrstuvwxyz";
	const char plain[] = "BLOWFISH";
	unsigned char cypher[8];
	char back[9] = {0};

	BlowfishEngine engine;
	engine.Submit_Key(key, (int)strlen(key));
	ASSERT_EQ(engine.Encrypt(plain, 8, cypher), 8);
	// Bruce Schneier's test vector for this key and text.
	EXPECT_EQ(Hex(cypher, 8), "324ed0fef413a203");
	ASSERT_EQ(engine.Decrypt(cypher, 8, back), 8);
	EXPECT_STREQ(back, plain);
}

TEST(Random, Sequences)
{
	RandomClass random(12345);
	int a = random(); int b = random(); int c = random();
	EXPECT_EQ(a, 30469); EXPECT_EQ(b, 16649); EXPECT_EQ(c, 6471);

	Random3Class random3(12345, 678);
	int d = random3(); int e = random3(); int f = random3();
	EXPECT_EQ(d, 1293093446); EXPECT_EQ(e, 597588770); EXPECT_EQ(f, -1869231472);
}

TEST(Matrix3D, Inverse)
{
	Matrix3D m(true);
	m.Rotate_X(0.3f);
	m.Rotate_Z(-1.1f);
	m.Scale(2.0f, 0.5f, 3.0f);
	m.Set_Translation(Vector3(10.0f, -4.0f, 7.5f));

	Matrix3D inv;
	m.Get_Inverse(inv);
	Matrix3D product;
	Matrix3D::Multiply(m, inv, &product);
	for (int row = 0; row < 3; ++row) {
		for (int col = 0; col < 4; ++col) {
			EXPECT_NEAR(product[row][col], row == col ? 1.0f : 0.0f, 1e-5f) << row << "," << col;
		}
	}
}

TEST(StringClass, Format)
{
	StringClass name("world", true);
	StringClass text;
	text.Format("hello %s %d", (const char *)name, 42);
	EXPECT_STREQ((const char *)text, "hello world 42");

	StringClass wide;
	EXPECT_TRUE(wide.Copy_Wide(WIDE_TEXT("wide text")));
	EXPECT_STREQ((const char *)wide, "wide text");
}

TEST(SysTimeClass, Advances)
{
	unsigned long start = SystemTime.Get();
	ThreadClass::Sleep_Ms(20);
	unsigned long elapsed = SystemTime.Get() - start;
	EXPECT_GE(elapsed, 15u);
	EXPECT_LT(elapsed, 2000u);
}

class CountingThread : public ThreadClass
{
public:
	CountingThread(CriticalSectionClass &lock, int &counter) : ThreadClass("counting"), Lock(lock), Counter(counter) {}
	// Before the derived part is gone, as for every ThreadClass.
	virtual ~CountingThread() { Stop(); }

protected:
	virtual void Thread_Function()
	{
		for (int i = 0; i < 1000; ++i) {
			CriticalSectionClass::LockClass guard(Lock);
			++Counter;
		}
	}

private:
	CriticalSectionClass &Lock;
	int &Counter;
};

TEST(ThreadClass, RunsAndLocks)
{
	CriticalSectionClass lock;
	int counter = 0;
	{
		// One ThreadClass only: the threads register in an unlocked list (except.cpp), so
		// two at once may corrupt it. The main thread competes for the lock instead.
		CountingThread thread(lock, counter);
		thread.Execute();
		for (int i = 0; i < 1000; ++i) {
			CriticalSectionClass::LockClass guard(lock);
			++counter;
		}
		// The destructor waits for the thread.
	}
	EXPECT_EQ(counter, 2000);

	MutexClass mutex;
	{
		MutexClass::LockClass outer(mutex, 0);
		MutexClass::LockClass inner(mutex, 0);	// recursive, like a Windows mutex
		EXPECT_FALSE(outer.Failed());
		EXPECT_FALSE(inner.Failed());
	}
}

TEST(WWMath, FloatToInt)
{
	const struct { float value; int chop; int floor; } values[] =
	{
		{ 0.0f, 0, 0 }, { -0.0f, 0, 0 }, { 0.25f, 0, 0 }, { -0.25f, 0, -1 }, { 1.0f, 1, 1 }, { -1.0f, -1, -1 },
		{ 1.5f, 1, 1 }, { -1.5f, -1, -2 }, { 1000.75f, 1000, 1000 }, { -1000.75f, -1000, -1001 },
		{ 1e-30f, 0, 0 }, { -1e-30f, 0, -1 }, { 16777216.0f, 16777216, 16777216 },
	};
	for (const auto & v : values)
	{
		EXPECT_EQ(WWMath::Float_To_Int_Chop(v.value), v.chop) << v.value;
		EXPECT_EQ(WWMath::Float_To_Int_Floor(v.value), v.floor) << v.value;
	}
}
