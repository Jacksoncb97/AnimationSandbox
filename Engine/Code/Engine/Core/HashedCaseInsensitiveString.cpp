#include "Engine/Core/HashedCaseInsensitiveString.hpp"
//--------------------------------------------------------------------------------------------
HashedCaseInsensitiveString::HashedCaseInsensitiveString(std::string const& string)
{
	m_caseIntactString = string;
	CalculateStringHash();
}

//--------------------------------------------------------------------------------------------
HashedCaseInsensitiveString::HashedCaseInsensitiveString(char const* text)
{
	m_caseIntactString = text;
	CalculateStringHash();
}

//--------------------------------------------------------------------------------------------
std::string const& HashedCaseInsensitiveString::GetCaseSensitiveString() const
{
	return m_caseIntactString;
}

//--------------------------------------------------------------------------------------------
char const* HashedCaseInsensitiveString::c_str() const
{
	return m_caseIntactString.c_str();
}

//--------------------------------------------------------------------------------------------
bool HashedCaseInsensitiveString::operator<(HashedCaseInsensitiveString const& other) const
{
	if (m_hashCode != other.m_hashCode)
	{
		return m_hashCode < other.m_hashCode;	
	}
	else
	{
		return _stricmp(m_caseIntactString.c_str(), other.m_caseIntactString.c_str()) < 0;
	}
}

//--------------------------------------------------------------------------------------------
bool HashedCaseInsensitiveString::operator==(HashedCaseInsensitiveString const& other) const
{
	if (m_hashCode != other.m_hashCode)
	{
		return false;
	}
	else
	{
		return _stricmp(m_caseIntactString.c_str(), other.m_caseIntactString.c_str()) == 0;
	}
}

//--------------------------------------------------------------------------------------------
void HashedCaseInsensitiveString::operator=(std::string const& string)
{
	m_caseIntactString = string;
	CalculateStringHash();
}

//--------------------------------------------------------------------------------------------
void HashedCaseInsensitiveString::operator=(HashedCaseInsensitiveString const& copyFrom)
{
	m_hashCode = copyFrom.m_hashCode;
	m_caseIntactString = copyFrom.m_caseIntactString;
}

//--------------------------------------------------------------------------------------------
void HashedCaseInsensitiveString::CalculateStringHash()
{
	m_hashCode = 0;
	for (int i = 0; i < (int)m_caseIntactString.size(); i++) 
	{
		m_hashCode *= 31;
		m_hashCode += (uint32_t)tolower(m_caseIntactString[i]);
	}
}

