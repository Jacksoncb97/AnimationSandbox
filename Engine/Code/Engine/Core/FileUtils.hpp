#pragma once
#include "Engine/Core/EngineCommon.hpp"
//Change these to return int for error reasons?
bool		DoesFileExist( std::string const& fileName );
void		FileReadToBuffer( std::vector<uint8_t>& outBuffer, std::string const& fileName );
void		FileReadToString( std::string& outString, std::string const& fileName );
void		FileWriteFromBuffer( std::vector<uint8_t> const& inBuffer, std::string const& fileName );
void		WriteBytes( void const* data, size_t numBytes, char const* filename);
void		ReadBytes( void* data, size_t numBytes, char const* filename);
size_t		GetNumBytes(char const* filename);