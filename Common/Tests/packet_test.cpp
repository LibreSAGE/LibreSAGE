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

// Tests of the packets of the network code (GameNetwork/NetPacket.cpp and NetCommandWrapperList.cpp)
// with content that no game sends: names that are too long, parts of a command that do not fit in it
// and repeated commands without the command they repeat.

#include <gtest/gtest.h>

#include <string.h>

#include <string>

#include "PreRTS.h"

#include "GameNetwork/NetCommandList.h"
#include "GameNetwork/NetCommandWrapperList.h"
#include "GameNetwork/NetPacket.h"

namespace
{

// The entries of a packet, see NetPacket::getCommandList().
class PacketBuilder
{
public:
	PacketBuilder& type(NetCommandType value) { m_bytes += 'T'; m_bytes += (char)value; return *this; }
	PacketBuilder& player(UnsignedByte value) { m_bytes += 'P'; m_bytes += (char)value; return *this; }
	PacketBuilder& data() { m_bytes += 'D'; return *this; }
	PacketBuilder& repeat() { m_bytes += 'Z'; return *this; }
	PacketBuilder& string(const std::string& value) { m_bytes += value; m_bytes += '\0'; return *this; }
	template <class Value> PacketBuilder& number(Value value)
	{
		m_bytes.append((const char *)&value, sizeof(value));
		return *this;
	}

	NetCommandList *read() const
	{
		TransportMessage message;
		memset(&message, 0, sizeof(message));
		EXPECT_LE(m_bytes.size(), (size_t)MAX_PACKET_SIZE);
		memcpy(message.data, m_bytes.data(), m_bytes.size());
		message.length = (Int)m_bytes.size();
		NetPacket *packet = newInstance(NetPacket)(&message);
		NetCommandList *commands = packet->getCommandList();
		packet->deleteInstance();
		return commands;
	}

private:
	std::string m_bytes;
};

Int countCommands(NetCommandList *commands)
{
	Int count = 0;
	for (NetCommandRef *ref = commands->getFirstMessage(); ref != NULL; ref = ref->getNext())
		++count;
	return count;
}

void announceFile(size_t nameLength, size_t expectedLength)
{
	const std::string name(nameLength, 'a');
	NetCommandList *commands = PacketBuilder().type(NETCOMMANDTYPE_FILEANNOUNCE).data()
		.string(name).number<UnsignedShort>(0x1234).number<UnsignedByte>(0x56).read();
	ASSERT_EQ(countCommands(commands), 1);
	NetFileAnnounceCommandMsg *msg = (NetFileAnnounceCommandMsg *)commands->getFirstMessage()->getCommand();
	EXPECT_EQ(msg->getPortableFilename().str(), name.substr(0, expectedLength));
	// What follows the name is read from the right position.
	EXPECT_EQ(msg->getFileID(), 0x1234);
	EXPECT_EQ(msg->getPlayerMask(), 0x56);
	commands->deleteInstance();
}

// Gives a part of a command of totalLength bytes in two parts to the list, and returns its progress.
Int addChunk(UnsignedInt number, UnsignedInt totalLength, UnsignedInt offset, UnsignedInt length)
{
	NetWrapperCommandMsg *msg = newInstance(NetWrapperCommandMsg);
	UnsignedByte bytes[1024];
	memset(bytes, 0, sizeof(bytes));
	msg->setWrappedCommandID(7);
	msg->setChunkNumber(number);
	msg->setNumChunks(2);
	msg->setTotalDataLength(totalLength);
	msg->setDataOffset(offset);
	msg->setData(bytes, length);
	NetCommandRef *ref = NEW_NETCOMMANDREF(msg);
	msg->detach();

	NetCommandWrapperList *list = newInstance(NetCommandWrapperList);
	list->processWrapper(ref);
	const Int percent = list->getPercentComplete(7);
	list->deleteInstance();
	ref->deleteInstance();
	return percent;
}

} // namespace

TEST(Packet, FileName)
{
	announceFile(20, 20);
	announceFile(_MAX_PATH - 1, _MAX_PATH - 1);
}

TEST(Packet, RepeatedAck)
{
	NetCommandList *commands = PacketBuilder().player(1).type(NETCOMMANDTYPE_ACKSTAGE1).data()
		.number<UnsignedShort>(10).number<UnsignedByte>(2).repeat().read();
	ASSERT_EQ(countCommands(commands), 2);
	NetAckStage1CommandMsg *msg = (NetAckStage1CommandMsg *)commands->getFirstMessage()->getNext()->getCommand();
	EXPECT_EQ(msg->getCommandID(), 11);
	EXPECT_EQ(msg->getOriginalPlayerID(), 2);
	commands->deleteInstance();
}

TEST(Packet, ChunkInRange)
{
	EXPECT_EQ(addChunk(0, 100, 0, 50), 50);
	EXPECT_EQ(addChunk(1, 100, 50, 50), 50);
}

// The Debug and Internal builds stop at these with DEBUG_CRASH.
#if !defined(_DEBUG) && !defined(_INTERNAL)

TEST(Packet, FileNameTooLong)
{
	announceFile(_MAX_PATH, _MAX_PATH - 1);
	announceFile(400, _MAX_PATH - 1);
}

TEST(Packet, RepeatWithoutCommand)
{
	NetCommandList *commands = PacketBuilder().type(NETCOMMANDTYPE_ACKSTAGE1).repeat().read();
	EXPECT_EQ(countCommands(commands), 0);
	commands->deleteInstance();
}

TEST(Packet, RepeatOfAnotherType)
{
	NetCommandList *commands = PacketBuilder().type(NETCOMMANDTYPE_KEEPALIVE).data()
		.type(NETCOMMANDTYPE_ACKSTAGE1).repeat().read();
	EXPECT_EQ(countCommands(commands), 1);
	commands->deleteInstance();
}

TEST(Packet, ChunkOutOfRange)
{
	EXPECT_EQ(addChunk(2, 100, 0, 50), 0);
	EXPECT_EQ(addChunk(0, 100, 100, 1), 0);
	EXPECT_EQ(addChunk(0, 100, 51, 50), 0);
	EXPECT_EQ(addChunk(0, 100, 0xffffffff, 50), 0);
	EXPECT_EQ(addChunk(0, 1024, 0, MAX_PACKET_SIZE + 1), 0);
}

#endif
