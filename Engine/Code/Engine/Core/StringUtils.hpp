#pragma once
//-----------------------------------------------------------------------------------------------
#include <vector>
#include <string>

typedef std::vector<std::string>		Strings;

//-----------------------------------------------------------------------------------------------
const std::string Stringf( char const* format, ... );
const std::string Stringf( int maxLength, char const* format, ... );
Strings	SplitStringOnDelimiter( const std::string& originalString, char delimiterToSplitOn, bool keepQuotesTogether = false );
void DebuggerPrintStrings(Strings const& strings);
