#include "Engine/Core/FileUtils.hpp"
#include <stdio.h>

//--------------------------------------------------------------------------------------------
bool DoesFileExist(std::string const& fileName)
{
	FILE* fp = nullptr;
	errno_t err = fopen_s(&fp, fileName.c_str(), "rb");
	if (err != 0)
	{
		return false;
	}
	else
	{
		fclose(fp);
		return true;
	}
}

//--------------------------------------------------------------------------------------------
void FileReadToBuffer(std::vector<uint8_t>& outBuffer, std::string const& fileName)
{
	FILE* fp = nullptr;
	errno_t err = fopen_s(&fp, fileName.c_str(), "rb");

	if (err != 0)
	{
		ERROR_RECOVERABLE(Stringf("File %s was not opened", fileName.c_str()));
		return;
	}

	fseek(fp, 0, SEEK_END);
	size_t size = (size_t) ftell(fp);
	fseek(fp, 0, SEEK_SET);

	outBuffer.resize( size );

	fread(outBuffer.data(), 1, size, fp);

	err = fclose(fp);
	if ( err != 0 )
	{
		ERROR_RECOVERABLE(Stringf("File %s was not closed",fileName.c_str()));
	}
}

//--------------------------------------------------------------------------------------------
void FileReadToString(std::string& outString, std::string const& fileName)
{
	std::vector<uint8_t> tempBuffer;
	FileReadToBuffer(tempBuffer, fileName);
	std::vector<uint8_t>::iterator bufferBegin = tempBuffer.begin();
	std::vector<uint8_t>::iterator bufferEnd = tempBuffer.end();
	outString = std::string( bufferBegin, bufferEnd );
}

//--------------------------------------------------------------------------------------------
void FileWriteFromBuffer(std::vector<uint8_t> const& inBuffer,std::string const& fileName)
{
	FILE* fp = nullptr;
	errno_t err = fopen_s(&fp, fileName.c_str(), "wb");
	if (err != 0)
	{
		ERROR_RECOVERABLE(Stringf("Error opening file %s for write", fileName.c_str()));
		return;
	}

	fwrite(inBuffer.data(), sizeof(uint8_t), inBuffer.size(), fp);

	err = fclose(fp);
	if ( err != 0 )
	{
		ERROR_RECOVERABLE(Stringf("File %s was not closed",fileName.c_str()));
	}
}

//--------------------------------------------------------------------------------------------
void WriteBytes(void const* data, size_t numBytes, char const* filename)
{
	FILE* fp;
	errno_t err = fopen_s(&fp, filename, "wb");
	if (err != 0)
	{
		ERROR_RECOVERABLE(Stringf("Error opening file %s for write", filename));
		return;
	}

	fseek(fp, 0, SEEK_SET);
	fwrite(data, sizeof(uint8_t), numBytes, fp);

	err = fclose(fp);
	if (err != 0)
	{
		ERROR_RECOVERABLE(Stringf("File %s was not closed",filename));
	}
}

//--------------------------------------------------------------------------------------------
void ReadBytes(void* data, size_t numBytes, char const* filename)
{
	FILE* fp;

	errno_t err = fopen_s(&fp, filename, "rb");

	if (err != 0)
	{
		ERROR_RECOVERABLE(Stringf("File %s was not opened", filename));
		return;
	}

	fread(data, sizeof(uint8_t), numBytes, fp);

	err = fclose(fp);
	if ( err != 0 )
	{
		ERROR_RECOVERABLE(Stringf("File %s was not closed",filename));
	}
}

//--------------------------------------------------------------------------------------------
size_t GetNumBytes(char const* filename)
{
	FILE* fp;

	errno_t err = fopen_s(&fp, filename, "rb");
	if (err != 0)
	{
		ERROR_RECOVERABLE(Stringf("File %s was not opened", filename));
		return 0;
	}

	fseek(fp, 0, SEEK_END);
	size_t size = (size_t) ftell(fp);
	fseek(fp, 0, SEEK_SET);

	fclose(fp);

	return size;
}
