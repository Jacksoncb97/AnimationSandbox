#pragma once
#include "Engine/Core/StringUtils.hpp"
#include "ThirdParty/TinyXML2/tinyxml2.h"

struct Rgba8;
struct Vec2;
struct IntVec2;
struct Vec3;
struct EulerAngles;
struct FloatRange;
struct IntRange;
struct AABB3;

//--------------------------------------------------------------------------------------------
typedef tinyxml2::XMLElement	XmlElement;
typedef tinyxml2::XMLDocument	XmlDocument;
typedef tinyxml2::XMLAttribute	XmlAttribute;

//--------------------------------------------------------------------------------------------
int			ParseXmlAttribute( XmlElement const& element, char const* attributeName, int defaultValue );
char		ParseXmlAttribute( XmlElement const& element, char const* attributeName, char defaultValue );
bool		ParseXmlAttribute( XmlElement const& element, char const* attributeName, bool defaultValue );
float		ParseXmlAttribute( XmlElement const& element, char const* attributeName, float defaultValue );
Rgba8		ParseXmlAttribute( XmlElement const& element, char const* attributeName, Rgba8 const& defaultValue );
Vec2		ParseXmlAttribute( XmlElement const& element, char const* attributeName, Vec2 const& defaultValue );
IntVec2		ParseXmlAttribute( XmlElement const& element, char const* attributeName, IntVec2 const& defaultValue );
IntRange	ParseXmlAttribute( XmlElement const& element, char const* attributeName, IntRange const& defaultValue );
std::string ParseXmlAttribute( XmlElement const& element, char const* attributeName, char const* defaultValue );
std::string ParseXmlAttribute( XmlElement const& element, char const* attributeName, std::string const& defaultValue );
Strings		ParseXmlAttribute( XmlElement const& element, char const* attributeName, Strings const& defaultValue );
Vec3		ParseXmlAttribute( XmlElement const& element, char const* attributeName, Vec3 const& defaultValue );
EulerAngles	ParseXmlAttribute( XmlElement const& element, char const* attributeName, EulerAngles const& defaultValue );
FloatRange	ParseXmlAttribute( XmlElement const& element, char const* attributeName, FloatRange const& defaultValue );
AABB3		ParseXmlAttribute( XmlElement const& element, char const* attributeName, AABB3 const& defaultValue );
