#pragma once
#include <string>

//--------------------------------------------------------------------------------------------
class HashedCaseInsensitiveString
{
public:
	HashedCaseInsensitiveString() {};
	HashedCaseInsensitiveString(std::string const& string);
	HashedCaseInsensitiveString(char const* text);
	~HashedCaseInsensitiveString() {};

	std::string const& GetCaseSensitiveString() const;
	char const*	c_str() const;

	//operators (const)
	bool operator<( HashedCaseInsensitiveString const& other ) const;
	bool operator==( HashedCaseInsensitiveString const& other ) const;

	//operators (non const)
	void operator=( HashedCaseInsensitiveString const& copyFrom );
	void operator=( std::string const& string );

private:
	void CalculateStringHash();

private:
	uint32_t m_hashCode = 0;
	std::string m_caseIntactString;
};
