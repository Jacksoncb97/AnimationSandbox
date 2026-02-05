#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include <stdarg.h>


//-----------------------------------------------------------------------------------------------
constexpr int STRINGF_STACK_LOCAL_TEMP_LENGTH = 2048;


//-----------------------------------------------------------------------------------------------
const std::string Stringf( char const* format, ... )
{
	char textLiteral[ STRINGF_STACK_LOCAL_TEMP_LENGTH ];
	va_list variableArgumentList;
	va_start( variableArgumentList, format );
	vsnprintf_s( textLiteral, STRINGF_STACK_LOCAL_TEMP_LENGTH, _TRUNCATE, format, variableArgumentList );	
	va_end( variableArgumentList );
	textLiteral[ STRINGF_STACK_LOCAL_TEMP_LENGTH - 1 ] = '\0'; // In case vsnprintf overran (doesn't auto-terminate)

	return std::string( textLiteral );
}


//-----------------------------------------------------------------------------------------------
const std::string Stringf( int maxLength, char const* format, ... )
{
	char textLiteralSmall[ STRINGF_STACK_LOCAL_TEMP_LENGTH ];
	char* textLiteral = textLiteralSmall;
	if( maxLength > STRINGF_STACK_LOCAL_TEMP_LENGTH )
		textLiteral = new char[ maxLength ];

	va_list variableArgumentList;
	va_start( variableArgumentList, format );
	vsnprintf_s( textLiteral, maxLength, _TRUNCATE, format, variableArgumentList );	
	va_end( variableArgumentList );
	textLiteral[ maxLength - 1 ] = '\0'; // In case vsnprintf overran (doesn't auto-terminate)

	std::string returnValue( textLiteral );
	if( maxLength > STRINGF_STACK_LOCAL_TEMP_LENGTH )
		delete[] textLiteral;

	return returnValue;
}

//--------------------------------------------------------------------------------------------
Strings SplitStringOnDelimiter(const std::string& originalString, char delimiterToSplitOn, bool keepQuotesTogether /*= false*/)
{
	Strings splitStrings;
	std::string currString;
	bool quoteStarted = false;
	for (int charIdx = 0; charIdx < originalString.size(); charIdx++)
	{
		if (keepQuotesTogether && originalString[charIdx] == '"')
		{
			quoteStarted = !quoteStarted;
			continue;
		}

		if (originalString[charIdx] == delimiterToSplitOn && !quoteStarted)
		{
			splitStrings.push_back(currString);
			currString.clear();
		}
		else
		{
			currString.push_back(originalString[charIdx]);
		}
	}
	splitStrings.push_back(currString);

	return splitStrings;
}

//--------------------------------------------------------------------------------------------
void DebuggerPrintStrings(Strings const& strings)
{
	for (int i = 0; i < strings.size(); i++)
	{
		DebuggerPrintf(strings[i].c_str());
	}
}



