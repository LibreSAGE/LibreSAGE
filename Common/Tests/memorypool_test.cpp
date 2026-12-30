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

// The memorypool library (Common/Libraries/Source/memorypool), with the settings of
// library_stubs.cpp: pools of blocks, and the allocator behind operator new.

#include <gtest/gtest.h>

#include <string.h>

#include "Common/GameMemory.h"

namespace
{

bool isZero(const void *data, int size)
{
	const char *bytes = (const char *)data;
	for (int i = 0; i < size; ++i)
		if (bytes[i] != 0)
			return false;
	return true;
}

} // namespace

// With AddressSanitizer the pools leave each block to it, and count none.
#ifndef RTS_ASAN
// The numbers of blocks have to be multiples of 4.
TEST(MemoryPoolTest, GivesFreedBlocksOutAgain)
{
	// The factory keeps the pointer and expects the same one, not only the same text.
	static const char NAME[] = "GivesFreedBlocksOutAgain";
	MemoryPool *pool = TheMemoryPoolFactory->createMemoryPool(NAME, 40, 4, 4);
	EXPECT_EQ(TheMemoryPoolFactory->findMemoryPool(NAME), pool);
	EXPECT_GE(pool->getAllocationSize(), 40);
	EXPECT_EQ(pool->getInitialBlockCount(), 4);

	void *first = pool->allocateBlock("test");
	void *second = pool->allocateBlock("test");
	EXPECT_NE(first, second);
	EXPECT_EQ(pool->getUsedBlockCount(), 2);
	EXPECT_EQ(pool->getFreeBlockCount(), 2);

	pool->freeBlock(first);
	EXPECT_EQ(pool->getFreeBlockCount(), 3);
	EXPECT_EQ(pool->allocateBlock("test"), first);

	pool->freeBlock(first);
	pool->freeBlock(second);
	TheMemoryPoolFactory->destroyMemoryPool(pool);
	EXPECT_TRUE(TheMemoryPoolFactory->findMemoryPool(NAME) == NULL);
}

TEST(MemoryPoolTest, GrowsWhenItIsFull)
{
	MemoryPool *pool = TheMemoryPoolFactory->createMemoryPool("GrowsWhenItIsFull", 16, 4, 8);
	void *blocks[5];
	for (int i = 0; i < 5; ++i)
		blocks[i] = pool->allocateBlock("test");
	EXPECT_EQ(pool->getTotalBlockCount(), 12);
	EXPECT_EQ(pool->getPeakBlockCount(), 5);
	for (int i = 0; i < 5; ++i)
		pool->freeBlock(blocks[i]);
	TheMemoryPoolFactory->destroyMemoryPool(pool);
}

#endif // RTS_ASAN

TEST(MemoryPoolTest, BlocksAreZero)
{
	MemoryPool *pool = TheMemoryPoolFactory->createMemoryPool("BlocksAreZero", 64, 4, 4);
	void *block = pool->allocateBlock("test");
	EXPECT_TRUE(isZero(block, 64));
	memset(block, 0x55, 64);
	pool->freeBlock(block);
	block = pool->allocateBlock("test");	// the same one
	EXPECT_TRUE(isZero(block, 64));
	pool->freeBlock(block);
	TheMemoryPoolFactory->destroyMemoryPool(pool);
}

// Small sizes come from pools, larger ones from the system.
TEST(DynamicMemoryAllocatorTest, AllocatesEverySize)
{
	for (int size = 1; size <= 5000; size += 7) {
		char *data = (char *)TheDynamicMemoryAllocator->allocateBytes(size, "test");
		ASSERT_TRUE(data != NULL);
		ASSERT_TRUE(isZero(data, size)) << size;
		ASSERT_GE(TheDynamicMemoryAllocator->getActualAllocationSize(size), size);
		memset(data, 0x55, size);
		TheDynamicMemoryAllocator->freeBytes(data);
	}
}

// Compilers may drop a new expression whose memory is not used, but not these calls.
TEST(DynamicMemoryAllocatorTest, IsBehindOperatorNew)
{
	char *data = (char *)::operator new(100);
	EXPECT_TRUE(isZero(data, 100));
	::operator delete(data);
	data = (char *)::operator new[](3000);
	EXPECT_TRUE(isZero(data, 3000));
	::operator delete[](data);
}
