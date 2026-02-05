#include "Engine/Core/NamedStrings.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Math/FloatRange.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Core/XmlUtils.hpp"

//--------------------------------------------------------------------------------------------
void NamedStrings::PopulateFromXmlElementAttributes(XmlElement const& element)
{
	tinyxml2::XMLAttribute const* attribute = element.FirstAttribute();
	while (attribute)
	{
		m_keyValuePairs[attribute->Name()] = attribute->Value();
		attribute = attribute->Next();
	}
}

//--------------------------------------------------------------------------------------------
void NamedStrings::SetValue(std::string const& keyName, std::string const& newValue)
{
	m_keyValuePairs[keyName] = newValue;
}

//--------------------------------------------------------------------------------------------
std::string NamedStrings::GetValue(std::string const& keyName, std::string const& defaultValue) const
{
	std::map<std::string, std::string>::const_iterator iter = m_keyValuePairs.find(keyName);
	if (iter != m_keyValuePairs.end())
	{
		return iter->second;
	}
	return defaultValue;
}

//--------------------------------------------------------------------------------------------
bool NamedStrings::GetValue(std::string const& keyName, bool defaultValue) const
{
	std::map<std::string,std::string>::const_iterator iter = m_keyValuePairs.find(keyName);
	if (iter != m_keyValuePairs.end())
	{
		//looks pretty whack, consider changing in the future
		std::string const& valueAsString = iter->second;
		if (!(valueAsString.compare("True") && valueAsString.compare("true") && valueAsString.compare("t")
			&& valueAsString.compare("T") && valueAsString.compare("1")))
		{
			return true;
		}
		else
		{
			return false;
		}
	}

	return defaultValue;
}

//--------------------------------------------------------------------------------------------
int NamedStrings::GetValue(std::string const& keyName, int defaultValue) const
{
	std::map<std::string,std::string>::const_iterator iter = m_keyValuePairs.find(keyName);
	if(iter != m_keyValuePairs.end())
	{
		return atoi(iter->second.c_str());
	}
	return defaultValue;
}

//--------------------------------------------------------------------------------------------
float NamedStrings::GetValue(std::string const& keyName, float defaultValue) const
{
	std::map<std::string,std::string>::const_iterator iter = m_keyValuePairs.find(keyName);
	if(iter != m_keyValuePairs.end())
	{
		return float(atof(iter->second.c_str()));
	}
	return defaultValue;
}

//--------------------------------------------------------------------------------------------
std::string NamedStrings::GetValue(std::string const& keyName, char const* defaultValue) const
{
	std::map<std::string,std::string>::const_iterator iter = m_keyValuePairs.find(keyName);
	if(iter != m_keyValuePairs.end())
	{
		return iter->second;
	}
	return std::string(defaultValue);
}

//--------------------------------------------------------------------------------------------
Rgba8 NamedStrings::GetValue(std::string const& keyName,Rgba8 const& defaultValue) const
{
	std::map<std::string,std::string>::const_iterator iter = m_keyValuePairs.find(keyName);
	Rgba8 returnColor = defaultValue;
	if(iter != m_keyValuePairs.end())
	{
		returnColor.SetFromText(iter->second.c_str());
	}
	return returnColor;
}

//--------------------------------------------------------------------------------------------
Vec2 NamedStrings::GetValue(std::string const& keyName,Vec2 const& defaultValue) const
{
	std::map<std::string,std::string>::const_iterator iter = m_keyValuePairs.find(keyName);
	Vec2 returnVec2 = defaultValue;
	if(iter != m_keyValuePairs.end())
	{
		returnVec2.SetFromText(iter->second.c_str());
	}
	return returnVec2;
}

//--------------------------------------------------------------------------------------------
IntVec2 NamedStrings::GetValue(std::string const& keyName,IntVec2 const& defaultValue) const
{
	std::map<std::string,std::string>::const_iterator iter = m_keyValuePairs.find(keyName);
	IntVec2 returnIntVec2 = defaultValue;
	if(iter != m_keyValuePairs.end())
	{
		returnIntVec2.SetFromText(iter->second.c_str());
	}
	return returnIntVec2;
}

//--------------------------------------------------------------------------------------------
FloatRange NamedStrings::GetValue(std::string const& keyName, FloatRange const& defaultValue) const
{
	std::map<std::string, std::string>::const_iterator iter = m_keyValuePairs.find(keyName);
	FloatRange returnVal = defaultValue;
	if (iter != m_keyValuePairs.end())
	{
		returnVal.SetFromText(iter->second.c_str());
	}

	return returnVal;
}
