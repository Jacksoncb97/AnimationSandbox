#include "Engine/Core/BufferUtils.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"

//--------------------------------------------------------------------------------------------
// 
// Buffer Writer Implementation
// 
//--------------------------------------------------------------------------------------------

//--------------------------------------------------------------------------------------------
BufferWriter::BufferWriter(std::vector<unsigned char>& buffer)
	:m_buffer(buffer)
{
	SetEndianMode(m_endianMode);
	m_nativeMode = GetNativeEndianness();
}

//--------------------------------------------------------------------------------------------
void BufferWriter::AppendByte(unsigned char data)
{
	m_buffer.push_back(data);
}

//--------------------------------------------------------------------------------------------
void BufferWriter::AppendChar(char data)
{
	//Not sure if anything else needs to be done here
	//size of char is implementation dependent?
	m_buffer.push_back((unsigned char)data);
}

//--------------------------------------------------------------------------------------------
void BufferWriter::AppendUnisgnedShort(unsigned short data)
{
	if (m_endianMode != m_nativeMode)
	{
		data = SwapTwoBytes((uint16_t)data);
	}

	AppendPrimitiveData(data);
}

//--------------------------------------------------------------------------------------------
void BufferWriter::AppendShort(short data)
{
	if (m_endianMode != m_nativeMode)
	{
		data = SwapTwoBytes((uint16_t)data);
	}
	AppendPrimitiveData(data);
}

//--------------------------------------------------------------------------------------------
void BufferWriter::AppendUint32(uint32_t data)
{
	if (m_endianMode != m_nativeMode)
	{
		data = SwapFourBytes(data);
	}

	AppendPrimitiveData(data);
}

//--------------------------------------------------------------------------------------------
void BufferWriter::AppendInt32(int32_t data)
{
	if (m_endianMode != m_nativeMode)
	{
		data = (int32_t)SwapFourBytes((uint32_t)data);
	}

	AppendPrimitiveData(data);
}

//--------------------------------------------------------------------------------------------
void BufferWriter::AppendUint64(uint64_t data)
{
	if (m_endianMode != m_nativeMode)
	{
		data = SwapEightBytes(data);
	}

	AppendPrimitiveData(data);
}

//--------------------------------------------------------------------------------------------
void BufferWriter::AppendInt64(int64_t data)
{
	if (m_endianMode != m_nativeMode)
	{
		data = (int64_t)SwapEightBytes((uint64_t) data);
	}
	AppendPrimitiveData(data);
}

//--------------------------------------------------------------------------------------------
void BufferWriter::AppendFloat(float data)
{
	if (m_endianMode != m_nativeMode)
	{
		SwapFourBytes((uint32_t*)&data);
	}

	AppendPrimitiveData(data);
}

//--------------------------------------------------------------------------------------------
void BufferWriter::AppendDouble(double data)
{
	if (m_endianMode != m_nativeMode)
	{
		SwapEightBytes((uint64_t*)&data);
	}
	AppendPrimitiveData(data);
}

//--------------------------------------------------------------------------------------------
void BufferWriter::AppendStringZeroTerminated(std::string const& data)
{
	for (int i = 0; i < (int)data.size(); i++)
	{
		AppendByte(data[i]);
	}
	AppendByte('\0');
}

//--------------------------------------------------------------------------------------------
void BufferWriter::AppendStringAfter32BitLength(std::string const& data)
{
	uint32_t stringSize = (uint32_t)data.size();
	if (m_nativeMode != m_endianMode)
	{
		stringSize = SwapFourBytes(stringSize);
	}

	AppendUint32(stringSize);
	for (int i = 0; i < (int)data.size(); i++)
	{
		AppendByte(data[i]);
	}
}

//--------------------------------------------------------------------------------------------
void BufferWriter::AppendVec2(Vec2 data)
{
	AppendFloat(data.x);
	AppendFloat(data.y);
}

//--------------------------------------------------------------------------------------------
void BufferWriter::AppendVec3(Vec3 data)
{
	AppendFloat(data.x);
	AppendFloat(data.y);
	AppendFloat(data.z);
}

//--------------------------------------------------------------------------------------------
void BufferWriter::AppendRgba8(Rgba8 data)
{
	AppendByte(data.r);
	AppendByte(data.g);
	AppendByte(data.b);
	AppendByte(data.a);
}

//--------------------------------------------------------------------------------------------
void BufferWriter::AppendAABB2(AABB2 data)
{
	AppendVec2(data.m_mins);
	AppendVec2(data.m_maxs);
}

//--------------------------------------------------------------------------------------------
void BufferWriter::AppendBuffer(std::vector<unsigned char> const& buffer)
{
	for (int i = 0; i < (int)buffer.size(); i++)
	{
		AppendByte(buffer[i]);
	}
}

//--------------------------------------------------------------------------------------------
void BufferWriter::UpdateUint32(size_t bufLocation, uint32_t data)
{
	int numBytes = sizeof(data);
	if (m_endianMode != m_nativeMode)
	{
		data = SwapFourBytes(data);
	}

	unsigned char* dataAsBytePtr = (unsigned char*)&data;
	for (int i = 0; i < numBytes; i++)
	{
		m_buffer[bufLocation + i] = dataAsBytePtr[i];
	}
}

//--------------------------------------------------------------------------------------------
void BufferWriter::SetEndianMode(eBufferEndianMode mode)
{
	switch (mode)
	{
		case eBufferEndianMode::NATIVE:
			m_endianMode = GetNativeEndianness();
			break;
		case eBufferEndianMode::LITTLE:
			m_endianMode = eBufferEndianMode::LITTLE;  
			break;
		case eBufferEndianMode::BIG:
			m_endianMode = eBufferEndianMode::BIG;
			break;
		default:
			ERROR_AND_DIE("Tried to set endian mode on buffer writer that's not supported!!");
			break;
	}
}

//--------------------------------------------------------------------------------------------
size_t BufferWriter::GetSize()
{
	return m_buffer.size();
}

//--------------------------------------------------------------------------------------------
std::vector<unsigned char>& BufferWriter::GetBuffer()
{
	return m_buffer;
}

//--------------------------------------------------------------------------------------------
// 
// Buffer Reader Implementation
// 
//--------------------------------------------------------------------------------------------
BufferReader::BufferReader(std::vector<unsigned char> const& buffer)
{
	//#ToDo if we store it like this, then if the buffer resizes while reading it
	//then our pointer will be dangling
	m_dataPtr = buffer.data();
	m_numBytes = buffer.size();

	SetEndianMode(m_endianMode);
	m_nativeMode = GetNativeEndianness();
}

//--------------------------------------------------------------------------------------------
BufferReader::BufferReader(unsigned char const* data, size_t numBytes)
	:m_dataPtr(data)
	,m_numBytes(numBytes)
{
	SetEndianMode(m_endianMode);
	m_nativeMode = GetNativeEndianness();
}

//--------------------------------------------------------------------------------------------
unsigned char BufferReader::ParseByte()
{
	unsigned char returnVal = m_dataPtr[m_currentReadPos];
	m_currentReadPos += 1;
	return returnVal;
}

//--------------------------------------------------------------------------------------------
char BufferReader::ParseChar()
{
	//sizeof char is implementation dependent
	//but for now just assume it's 1 byte
	char returnVal = (char)m_dataPtr[m_currentReadPos];
	m_currentReadPos += 1;
	return returnVal;
}

//--------------------------------------------------------------------------------------------
unsigned short BufferReader::ParseUshort()
{
	unsigned short* addrStart = (unsigned short*)&m_dataPtr[m_currentReadPos];
	m_currentReadPos += sizeof(unsigned short);

	if (m_endianMode != m_nativeMode)
	{
		*addrStart = SwapTwoBytes(*addrStart);
	}

	return *addrStart;
}

//--------------------------------------------------------------------------------------------
short BufferReader::ParseShort()
{
	short* addrStart = (short*)&m_dataPtr[m_currentReadPos];
	m_currentReadPos += sizeof(short);

	if (m_endianMode != m_nativeMode)
	{
		*addrStart = SwapTwoBytes(*addrStart);
	}
	return *addrStart;
}

//--------------------------------------------------------------------------------------------
uint32_t BufferReader::ParseUint32()
{
	uint32_t* addrStart = (uint32_t*)&m_dataPtr[m_currentReadPos];
	m_currentReadPos += sizeof(uint32_t);

	if (m_endianMode != m_nativeMode)
	{
		*addrStart = SwapFourBytes(*addrStart);
	}
	return *addrStart;
}

//--------------------------------------------------------------------------------------------
int32_t BufferReader::ParseInt32()
{
	int32_t* addrStart = (int32_t*)&m_dataPtr[m_currentReadPos];
	m_currentReadPos += sizeof(int32_t);

	if (m_endianMode != m_nativeMode)
	{
		*addrStart = SwapFourBytes(*addrStart);
	}
	return *addrStart;
}

//--------------------------------------------------------------------------------------------
uint64_t BufferReader::ParseUint64()
{
	uint64_t* addrStart = (uint64_t*)&m_dataPtr[m_currentReadPos];
	m_currentReadPos += sizeof(int64_t);

	if (m_endianMode != m_nativeMode)
	{
		*addrStart = SwapEightBytes(*addrStart);
	}
	return *addrStart;
}

//--------------------------------------------------------------------------------------------
int64_t BufferReader::ParseInt64()
{
	int64_t* addrStart = (int64_t*)&m_dataPtr[m_currentReadPos];
	m_currentReadPos += sizeof(int64_t);

	if (m_endianMode != m_nativeMode)
	{
		*addrStart = (int64_t)SwapEightBytes(*addrStart);
	}
	return *addrStart;
}

//--------------------------------------------------------------------------------------------
float BufferReader::ParseFloat()
{
	float* addrStart = (float*)&m_dataPtr[m_currentReadPos];
	m_currentReadPos += sizeof(float);

	if (m_endianMode != m_nativeMode)
	{
		SwapFourBytes((uint32_t*)addrStart);
	}
	return *addrStart;
}

double BufferReader::ParseDouble()
{
	double* addrStart = (double*)&m_dataPtr[m_currentReadPos];
	m_currentReadPos += sizeof(double);

	if (m_endianMode != m_nativeMode)
	{
		SwapEightBytes((uint64_t*)addrStart);
	}
	return *addrStart;
}

//--------------------------------------------------------------------------------------------
void BufferReader::ParseStringZeroTerminated(std::string& stringToParseInto)
{
	bool canParseMore = true;
	while(canParseMore)
	{
		unsigned char character = ParseByte();
		if (character == '\0')
		{
			canParseMore = false;
		}
		stringToParseInto.push_back(character);
	}
}

//--------------------------------------------------------------------------------------------
void BufferReader::ParseStringAfter32BitLength(std::string& stringToParseInto)
{
	uint32_t stringSize = ParseUint32();
	stringToParseInto.reserve(stringSize);
	for (uint32_t i = 0; i < stringSize; i++)
	{
		stringToParseInto.push_back(ParseByte());
	}
}

//--------------------------------------------------------------------------------------------
Vec2 BufferReader::ParseVec2()
{
	Vec2 returnVal;
	returnVal.x = ParseFloat();
	returnVal.y = ParseFloat();
	return returnVal;
}

//--------------------------------------------------------------------------------------------
Vec3 BufferReader::ParseVec3()
{
	Vec3 returnVal;
	returnVal.x = ParseFloat();
	returnVal.y = ParseFloat();
	returnVal.z = ParseFloat();
	return returnVal;
}

//--------------------------------------------------------------------------------------------
Rgba8 BufferReader::ParseRgba8()
{
	Rgba8 returnVal;
	returnVal.r = ParseByte();
	returnVal.g = ParseByte();
	returnVal.b = ParseByte();
	returnVal.a = ParseByte();
	return returnVal;
}

//--------------------------------------------------------------------------------------------
AABB2 BufferReader::ParseAABB2()
{
	AABB2 returnVal;
	returnVal.m_mins = ParseVec2();
	returnVal.m_maxs = ParseVec2();
	return returnVal;
}

//--------------------------------------------------------------------------------------------
void BufferReader::SetEndianMode(eBufferEndianMode mode)
{
	switch (mode)
	{
	case eBufferEndianMode::NATIVE:
		m_endianMode = GetNativeEndianness();
		break;
	case eBufferEndianMode::LITTLE:
		m_endianMode = eBufferEndianMode::LITTLE;
		break;
	case eBufferEndianMode::BIG:
		m_endianMode = eBufferEndianMode::BIG;
		break;
	default:
		ERROR_AND_DIE("Tried to set endian mode on buffer writer that's not supported!!");
		break;
	}
}

//--------------------------------------------------------------------------------------------
void BufferReader::SetReadPosition(size_t byteOffset)
{
	//#ToDo read position offset
	m_currentReadPos = byteOffset;
}

//--------------------------------------------------------------------------------------------
size_t BufferReader::GetReadPosition()
{
	return m_currentReadPos;
}

//--------------------------------------------------------------------------------------------
eBufferEndianMode GetNativeEndianness()
{
	int data = 0x01;
	unsigned char* dataPtr = (unsigned char*)&data;
	if (*dataPtr == 1)
	{
		return eBufferEndianMode::LITTLE;
	}
	else
	{
		return eBufferEndianMode::BIG;
	}
}

//--------------------------------------------------------------------------------------------
uint16_t SwapTwoBytes(uint16_t data)
{
	//0x1234
	//becomes
	//0x3412
	uint16_t returnVal;
	returnVal = ((data << 8) & 0xFF00) | ((data >> 8) & 0x00FF);

	return returnVal;
}

//--------------------------------------------------------------------------------------------
uint32_t SwapFourBytes(uint32_t data)
{
	//0x12345678
	//becomes
	//0x78563412

	uint32_t returnVal;
	returnVal = ((data << 24) & 0xFF000000) |
				((data << 8) &  0x00FF0000) |
				((data >> 8) &  0x0000FF00) |
				((data >> 24) & 0x000000FF);

	return returnVal;
}

//--------------------------------------------------------------------------------------------
void SwapFourBytes(uint32_t* dataPtr)
{
	*dataPtr = SwapFourBytes(*dataPtr);
}

//--------------------------------------------------------------------------------------------
uint64_t SwapEightBytes(uint64_t data)
{
	//0x1234567890111213
	//becomes
	//0x1312119078563412

	uint64_t returnVal;
	returnVal = ((data << 56) & 0xFF00000000000000) |
				((data << 40) & 0x00FF000000000000) |
				((data << 24) & 0x0000FF0000000000) |
				((data << 8)  & 0x000000FF00000000) |
				((data >> 8)  & 0x00000000FF000000) |
				((data >> 24) & 0x0000000000FF0000) |
				((data >> 40) & 0x000000000000FF00) |
				((data >> 56) & 0x00000000000000FF);
	return returnVal;
}

//--------------------------------------------------------------------------------------------
void SwapEightBytes(uint64_t* dataPtr)
{
	*dataPtr = SwapEightBytes(*dataPtr);
}

