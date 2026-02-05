#pragma once
#include "Engine/Core/EngineCommon.hpp"

//--------------------------------------------------------------------------------------------
enum class eBufferEndianMode
{
	NATIVE,
	LITTLE,
	BIG,
};

eBufferEndianMode	GetNativeEndianness();
uint16_t			SwapTwoBytes(uint16_t data);
uint32_t			SwapFourBytes(uint32_t data);
uint64_t			SwapEightBytes(uint64_t data);
void				SwapFourBytes(uint32_t* dataPtr);
void				SwapEightBytes(uint64_t* dataPtr);

//--------------------------------------------------------------------------------------------
// Buffer Writer
// Affords appending various data to a binary byte-buffer
//--------------------------------------------------------------------------------------------
class BufferWriter
{
public:
	BufferWriter(std::vector<unsigned char>& buffer);

	void AppendByte(unsigned char data);
	void AppendChar(char data);
	void AppendUnisgnedShort(unsigned short data);
	void AppendShort(short data);
	void AppendUint32(uint32_t data);
	void AppendInt32(int32_t data);
	void AppendUint64(uint64_t data);
	void AppendInt64(int64_t data);
	void AppendFloat(float data);
	void AppendDouble(double data);
	void AppendStringZeroTerminated(std::string const& data);
	void AppendStringAfter32BitLength(std::string const& data);
	void AppendVec2(Vec2 data);
	void AppendVec3(Vec3 data);
	void AppendRgba8(Rgba8 data);
	void AppendAABB2(AABB2 data);
	void AppendBuffer(std::vector<unsigned char> const& buffer);

	void UpdateUint32(size_t bufLocation, uint32_t data);

	void SetEndianMode(eBufferEndianMode mode);
	size_t GetSize();
	std::vector<unsigned char>& GetBuffer();

private:
	template <typename T>
	void AppendPrimitiveData(T data);

private:
	std::vector<unsigned char>& m_buffer;
	eBufferEndianMode m_endianMode = eBufferEndianMode::NATIVE;
	eBufferEndianMode m_nativeMode = eBufferEndianMode::NATIVE;
};

//--------------------------------------------------------------------------------------------
template <typename T>
void BufferWriter::AppendPrimitiveData(T data)
{
	int numBytes = sizeof(data);
	unsigned char* dataAsBytePtr = (unsigned char*)&data;
	for (int i = 0; i < numBytes; i++)
	{
		AppendByte(dataAsBytePtr[i]);
	}
}

//--------------------------------------------------------------------------------------------
// Buffer Reader
// affords scanning and parsing data from an existing binary buffer
//--------------------------------------------------------------------------------------------
class BufferReader
{
public:
	BufferReader(std::vector<unsigned char> const& buffer);
	BufferReader(unsigned char const* data, size_t numBytes);

	unsigned char	ParseByte();
	char			ParseChar();
	unsigned short	ParseUshort();
	short			ParseShort();
	uint32_t		ParseUint32();
	int32_t			ParseInt32();
	uint64_t		ParseUint64();
	int64_t			ParseInt64();
	float			ParseFloat();
	double			ParseDouble();
	void			ParseStringZeroTerminated(std::string& stringToParseInto);
	void			ParseStringAfter32BitLength(std::string& stringToParseInto);
	Vec2			ParseVec2();
	Vec3			ParseVec3();
	Rgba8			ParseRgba8();
	AABB2			ParseAABB2();

	void			SetEndianMode(eBufferEndianMode mode);
	void			SetReadPosition(size_t byteOffset);

	size_t			GetReadPosition();

private:
	unsigned char const* m_dataPtr = nullptr;
	size_t m_numBytes = 0;
	size_t m_currentReadPos = 0;
	eBufferEndianMode m_endianMode = eBufferEndianMode::NATIVE;
	eBufferEndianMode m_nativeMode = eBufferEndianMode::NATIVE;
};


