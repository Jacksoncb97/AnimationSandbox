#include "Engine/Core/XmlUtils.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/EulerAngles.hpp"
#include "Engine/Math/FloatRange.hpp"
#include "Engine/Math/AABB3.hpp"
#include "Engine/Math/IntRange.hpp"

//--------------------------------------------------------------------------------------------
int ParseXmlAttribute(XmlElement const& element,char const* attributeName,int defaultValue)
{
	tinyxml2::XMLAttribute const* attribute = element.FindAttribute(attributeName);
	if (attribute)
	{
		return attribute->IntValue();
	}
	else
	{
		return defaultValue;
	}
}

//--------------------------------------------------------------------------------------------
char ParseXmlAttribute(XmlElement const& element,char const* attributeName,char defaultValue)
{
	tinyxml2::XMLAttribute const* attribute = element.FindAttribute(attributeName);
	if (attribute)
	{
		return attribute->Value()[0];
	}
	else
	{
		return defaultValue;
	}
}

//--------------------------------------------------------------------------------------------
bool ParseXmlAttribute(XmlElement const& element, char const* attributeName, bool defaultValue)
{
	tinyxml2::XMLAttribute const* attribute = element.FindAttribute(attributeName);
	if(attribute)
	{
		return attribute->BoolValue();
	} 
	else
	{
		return defaultValue;
	}
}

//--------------------------------------------------------------------------------------------
float ParseXmlAttribute(XmlElement const& element,char const* attributeName,float defaultValue)
{
	tinyxml2::XMLAttribute const* attribute = element.FindAttribute(attributeName);
	if(attribute)
	{
		return attribute->FloatValue();
	} 
	else
	{
		return defaultValue;
	}
}

//--------------------------------------------------------------------------------------------
Rgba8 ParseXmlAttribute(XmlElement const& element, char const* attributeName, Rgba8 const& defaultValue)
{
	tinyxml2::XMLAttribute const* attribute = element.FindAttribute(attributeName);
	Rgba8 returnColor = defaultValue;
	if(attribute)
	{
		returnColor.SetFromText(attribute->Value());
	} 
	return returnColor;
}

//--------------------------------------------------------------------------------------------
Vec2 ParseXmlAttribute(XmlElement const& element, char const* attributeName, Vec2 const& defaultValue)
{
	tinyxml2::XMLAttribute const* attribute = element.FindAttribute(attributeName);
	Vec2 returnVec2 = defaultValue;
	if(attribute)
	{
		returnVec2.SetFromText(attribute->Value());
	}
	return returnVec2;
}

//--------------------------------------------------------------------------------------------
IntVec2 ParseXmlAttribute(XmlElement const& element,char const* attributeName,IntVec2 const& defaultValue)
{
	tinyxml2::XMLAttribute const* attribute = element.FindAttribute(attributeName);
	IntVec2 returnIntVec2 = defaultValue;
	if (attribute)
	{
		returnIntVec2.SetFromText(attribute->Value());
	}
	return returnIntVec2;
}

//--------------------------------------------------------------------------------------------
std::string ParseXmlAttribute(XmlElement const& element, char const* attributeName, std::string const& defaultValue)
{
	tinyxml2::XMLAttribute const* attribute = element.FindAttribute(attributeName);
	std::string returnString = defaultValue;

	if (attribute)
	{
		returnString = std::string(attribute->Value());
	}

	return returnString;
}

//--------------------------------------------------------------------------------------------
Strings ParseXmlAttribute(XmlElement const& element,char const* attributeName, Strings const& defaultValue)
{
	//I assume we use the ',' as delimiter
	tinyxml2::XMLAttribute const* attribute = element.FindAttribute(attributeName);
	Strings separatedStrings = defaultValue;
	
	if (attribute)
	{
		separatedStrings = SplitStringOnDelimiter(std::string(attribute->Value()),',');
	}

	return separatedStrings;
}

//--------------------------------------------------------------------------------------------
std::string ParseXmlAttribute(XmlElement const& element,char const* attributeName,char const* defaultValue)
{
	tinyxml2::XMLAttribute const* attribute = element.FindAttribute(attributeName);
	std::string returnString = std::string(defaultValue);

	if(attribute)
	{
		returnString = std::string(attribute->Value());
	}

	return returnString;
}

//--------------------------------------------------------------------------------------------
Vec3 ParseXmlAttribute(XmlElement const& element,char const* attributeName,Vec3 const& defaultValue)
{
	Vec3 returnValue = defaultValue;
	XmlAttribute const* attribute = element.FindAttribute( attributeName );
	if (attribute)
	{
		returnValue.SetFromText( attribute->Value() );
	}
	return returnValue;
}

//--------------------------------------------------------------------------------------------
EulerAngles ParseXmlAttribute(XmlElement const& element, char const* attributeName, EulerAngles const& defaultValue)
{
	EulerAngles returnValue = defaultValue;
	XmlAttribute const* attribute = element.FindAttribute( attributeName );
	if (attribute)
	{
		returnValue.SetFromText( attribute->Value() );
	}
	return returnValue;
}

//--------------------------------------------------------------------------------------------
FloatRange ParseXmlAttribute(XmlElement const& element, char const* attributeName, FloatRange const& defaultValue)
{
	FloatRange returnValue = defaultValue;
	XmlAttribute const* attribute = element.FindAttribute( attributeName );
	if (attribute)
	{
		returnValue.SetFromText( attribute->Value() );
	}
	return returnValue;
}

//--------------------------------------------------------------------------------------------
AABB3 ParseXmlAttribute(XmlElement const& element, char const* attributeName, AABB3 const& defaultValue)
{
	AABB3 returnVal = defaultValue;
	XmlAttribute const* attribute = element.FindAttribute( attributeName );
	if (attribute)
	{
		returnVal.SetFromText(attribute->Value());
	}

	return returnVal;
}

//--------------------------------------------------------------------------------------------
IntRange ParseXmlAttribute(XmlElement const& element, char const* attributeName, IntRange const& defaultValue)
{
	IntRange returnVal(defaultValue);
	XmlAttribute const* attribute = element.FindAttribute( attributeName );
	if (attribute)
	{
		returnVal.SetFromText(attribute->Value());
	}

	return returnVal;
}

