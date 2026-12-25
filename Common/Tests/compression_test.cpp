/*
**	Command & Conquer Generals(tm)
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

// Tests of the compression codecs behind CompressionManager: RefPack, which the game uses
// for maps and save games, and the other codecs of the library (LZHL, ZLib, BTree, Huff).

#include <gtest/gtest.h>

#include "Compression.h"

#include <string.h>
#include <string>
#include <vector>

namespace {

// Data that compresses well: text with repetitions, as in maps and INI files.
std::vector<UnsignedByte> makeText(size_t size)
{
	static const char *words[] = {
		"Object ", "AmericaTankCrusader ", "End\n", "  Side = America\n", "  BuildCost = 900\n",
		"Weapon ", "PRIMARY ", "CrusaderTankGun\n", "  ArmorSet\n", "    Armor = TankArmor\n",
	};
	std::vector<UnsignedByte> data;
	unsigned state = 12345;
	while (data.size() < size)
	{
		state = state * 1103515245u + 12345u;
		const char *word = words[(state >> 16) % (sizeof(words) / sizeof(words[0]))];
		data.insert(data.end(), word, word + strlen(word));
	}
	data.resize(size);
	return data;
}

// Data that does not compress: a deterministic pseudo-random byte stream.
std::vector<UnsignedByte> makeNoise(size_t size)
{
	std::vector<UnsignedByte> data(size);
	unsigned state = 0xC0FFEEu;
	for (size_t i = 0; i < size; ++i)
	{
		state = state * 1664525u + 1013904223u;
		data[i] = (UnsignedByte)(state >> 24);
	}
	return data;
}

std::vector<UnsignedByte> compress(CompressionType type, std::vector<UnsignedByte> &input)
{
	std::vector<UnsignedByte> output(CompressionManager::getMaxCompressedSize((Int)input.size(), type));
	Int len = CompressionManager::compressData(type, input.data(), (Int)input.size(), output.data(), (Int)output.size());
	output.resize(len > 0 ? len : 0);
	return output;
}

std::vector<UnsignedByte> decompress(std::vector<UnsignedByte> &input)
{
	std::vector<UnsignedByte> output(CompressionManager::getUncompressedSize(input.data(), (Int)input.size()));
	Int len = CompressionManager::decompressData(input.data(), (Int)input.size(), output.data(), (Int)output.size());
	output.resize(len > 0 ? len : 0);
	return output;
}

std::string typeName(const ::testing::TestParamInfo<CompressionType> &info)
{
	switch (info.param)
	{
		case COMPRESSION_REFPACK: return "RefPack";
		case COMPRESSION_NOXLZH: return "NoxLZH";
		case COMPRESSION_BTREE: return "BTree";
		case COMPRESSION_HUFF: return "Huff";
		default: return "ZLib" + std::to_string(info.param - COMPRESSION_ZLIB1 + 1);
	}
}

} // namespace

class Codec : public ::testing::TestWithParam<CompressionType>
{
};

TEST_P(Codec, RoundTripsText)
{
	for (size_t size : {16, 1000, 65536, 300000})
	{
		std::vector<UnsignedByte> input = makeText(size);
		std::vector<UnsignedByte> packed = compress(GetParam(), input);
		ASSERT_FALSE(packed.empty()) << "size " << size;
		EXPECT_EQ(decompress(packed), input) << "size " << size;
	}
}

TEST_P(Codec, RoundTripsNoise)
{
	std::vector<UnsignedByte> input = makeNoise(20000);
	std::vector<UnsignedByte> packed = compress(GetParam(), input);
	ASSERT_FALSE(packed.empty());
	EXPECT_EQ(decompress(packed), input);
}

TEST_P(Codec, WritesItsHeader)
{
	std::vector<UnsignedByte> input = makeText(5000);
	std::vector<UnsignedByte> packed = compress(GetParam(), input);
	ASSERT_GE(packed.size(), 8u);

	EXPECT_TRUE(CompressionManager::isDataCompressed(packed.data(), (Int)packed.size()));
	EXPECT_EQ(CompressionManager::getCompressionType(packed.data(), (Int)packed.size()), GetParam());
	EXPECT_EQ(CompressionManager::getUncompressedSize(packed.data(), (Int)packed.size()), 5000);
}

TEST_P(Codec, StaysWithinTheMaximumSize)
{
	for (size_t size : {100, 20000})
	{
		std::vector<UnsignedByte> input = makeNoise(size);
		std::vector<UnsignedByte> packed = compress(GetParam(), input);
		EXPECT_LE((Int)packed.size(), CompressionManager::getMaxCompressedSize((Int)size, GetParam()));
	}
}

TEST_P(Codec, ShrinksRedundantData)
{
	std::vector<UnsignedByte> input = makeText(100000);
	std::vector<UnsignedByte> packed = compress(GetParam(), input);
	ASSERT_FALSE(packed.empty());
	EXPECT_LT(packed.size(), input.size() * 3 / 4);
}

INSTANTIATE_TEST_SUITE_P(Compression, Codec,
	::testing::Values(
		COMPRESSION_REFPACK, COMPRESSION_NOXLZH,
		COMPRESSION_ZLIB1, COMPRESSION_ZLIB5, COMPRESSION_ZLIB9,
		COMPRESSION_BTREE, COMPRESSION_HUFF),
	typeName);

TEST(CompressionManager, PlainDataIsNotCompressed)
{
	std::vector<UnsignedByte> input = makeText(100);
	EXPECT_FALSE(CompressionManager::isDataCompressed(input.data(), (Int)input.size()));
	EXPECT_EQ(CompressionManager::getCompressionType(input.data(), (Int)input.size()), COMPRESSION_NONE);
}

TEST(CompressionManager, ShortDataIsNotCompressed)
{
	// Fewer than the 8 bytes of a header, even if they start like one.
	const char header[] = "EAR";
	EXPECT_EQ(CompressionManager::getCompressionType(header, 4), COMPRESSION_NONE);
}

TEST(CompressionManager, RejectsTooSmallOutput)
{
	std::vector<UnsignedByte> input = makeText(100);
	UnsignedByte output[4];
	EXPECT_EQ(CompressionManager::compressData(COMPRESSION_REFPACK, input.data(), (Int)input.size(), output, sizeof(output)), 0);
}

TEST(CompressionManager, NamesTheGameCodecs)
{
	EXPECT_EQ(CompressionManager::getPreferredCompression(), COMPRESSION_REFPACK);
	EXPECT_STREQ(CompressionManager::getCompressionNameByType(COMPRESSION_NONE), "No compression");
	EXPECT_STREQ(CompressionManager::getCompressionNameByType(COMPRESSION_REFPACK), "RefPack");
	EXPECT_STREQ(CompressionManager::getDecompressionNameByType(COMPRESSION_REFPACK), "d_RefPack");
}

// The header layout of the files the game writes: "EAR\0", then the uncompressed size as
// a little-endian 32-bit number.
TEST(CompressionManager, RefPackHeaderLayout)
{
	std::vector<UnsignedByte> input = makeText(4096);
	std::vector<UnsignedByte> packed = compress(COMPRESSION_REFPACK, input);
	ASSERT_GE(packed.size(), 8u);
	EXPECT_EQ(memcmp(packed.data(), "EAR\0", 4), 0);
	EXPECT_EQ(packed[4] | (packed[5] << 8) | (packed[6] << 16) | (packed[7] << 24), 4096);
	EXPECT_EQ(decompress(packed), input);
}
