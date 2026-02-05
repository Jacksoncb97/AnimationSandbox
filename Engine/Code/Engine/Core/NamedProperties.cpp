#include "Engine/Core/NamedProperties.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Math/FloatRange.hpp"

//--------------------------------------------------------------------------------------------
NamedProperties::~NamedProperties()
{
	for (auto iter = m_properties.begin(); iter != m_properties.end(); iter++)
	{
		delete iter->second;
		iter->second = nullptr;
	}

	m_properties.clear();
}

//--------------------------------------------------------------------------------------------
std::string NamedProperties::GetValue(std::string const& key, char const* defalutValue) const
{
	auto found = m_properties.find(key);

	if (found == m_properties.end())
		return defalutValue;

	NamedPropertyBase* const&  foundValue = found->second;
	NamedProperty<std::string>* foundValueOfStringType = dynamic_cast<NamedProperty<std::string>* > (foundValue);
	if (foundValueOfStringType)
	{
		return foundValueOfStringType->m_data.c_str();
	}
	else
	{
		return defalutValue;
	}
}

//--------------------------------------------------------------------------------------------
int NamedProperties::GetValue(std::string const& key, int defaultValue) const
{
	auto found = m_properties.find(key);
	if (found == m_properties.end())
		return defaultValue;

	NamedProperty<int>* foundOfIntType = dynamic_cast< NamedProperty<int>* >(found->second);
	if (foundOfIntType)
		return foundOfIntType->m_data;

	NamedProperty<std::string>* foundOfStringType = dynamic_cast< NamedProperty<std::string>* >(found->second);
	if (foundOfStringType)
		return atoi(foundOfStringType->m_data.c_str());

	return defaultValue;
}

//--------------------------------------------------------------------------------------------
float NamedProperties::GetValue(std::string const& key, float defaultValue) const
{
	auto found = m_properties.find(key);
	if (found == m_properties.end())
		return defaultValue;

	NamedProperty<float>* foundOfFloatType = dynamic_cast<NamedProperty<float>*>(found->second);
	if (foundOfFloatType)
		return foundOfFloatType->m_data;

	NamedProperty<std::string>* foundOfStringType = dynamic_cast<NamedProperty<std::string>*>(found->second);
	if (foundOfStringType)
		return (float)atof(foundOfStringType->m_data.c_str());

	return defaultValue;
}

//--------------------------------------------------------------------------------------------
Rgba8 NamedProperties::GetValue(std::string const& key, Rgba8 const& defaultValue) const
{
	auto found = m_properties.find(key);
	if (found == m_properties.end())
		return defaultValue;

	NamedProperty<Rgba8>* foundOfColorType = dynamic_cast<NamedProperty<Rgba8>*>(found->second);
	if (foundOfColorType)
		return foundOfColorType->m_data;

	NamedProperty<std::string>* foundOfStringType = dynamic_cast<NamedProperty<std::string>*>(found->second);
	if (foundOfStringType)
	{
		Rgba8 returnVal;
		returnVal.SetFromText(foundOfStringType->m_data.c_str());
		return returnVal;
	}

	return defaultValue;
}

//--------------------------------------------------------------------------------------------
Vec2 NamedProperties::GetValue(std::string const& key, Vec2 const& defaultValue) const
{
	auto found = m_properties.find(key);
	if (found == m_properties.end())
		return defaultValue;

	NamedProperty<Vec2>* foundOfVec2Type = dynamic_cast<NamedProperty<Vec2>*>(found->second);
	if (foundOfVec2Type)
		return foundOfVec2Type->m_data;

	NamedProperty<std::string>* foundOfStringType = dynamic_cast<NamedProperty<std::string>*>(found->second);
	if (foundOfStringType)
	{
		Vec2 returnVal;
		returnVal.SetFromText(foundOfStringType->m_data.c_str());
		return returnVal;
	}

	return defaultValue;
}

//--------------------------------------------------------------------------------------------
IntVec2 NamedProperties::GetValue(std::string const& key, IntVec2 const& defaultValue) const
{
	auto found = m_properties.find(key);
	if (found == m_properties.end())
		return defaultValue;

	NamedProperty<IntVec2>* foundOfIntVec2Type = dynamic_cast<NamedProperty<IntVec2>*>(found->second);
	if (foundOfIntVec2Type)
		return foundOfIntVec2Type->m_data;

	NamedProperty<std::string>* foundOfStringType = dynamic_cast<NamedProperty<std::string>*>(found->second);
	if (foundOfStringType)
	{
		IntVec2 returnVal;
		returnVal.SetFromText(foundOfStringType->m_data.c_str());
		return returnVal;
	}

	return defaultValue;
}

//--------------------------------------------------------------------------------------------
FloatRange NamedProperties::GetValue(std::string const& key, FloatRange const& defaultValue) const
{
	auto found = m_properties.find(key);
	if (found == m_properties.end())
		return defaultValue;

	NamedProperty<FloatRange>* foundOfFloatRangeType = dynamic_cast<NamedProperty<FloatRange>*>(found->second);
	if (foundOfFloatRangeType)
		return foundOfFloatRangeType->m_data;

	NamedProperty<std::string>* foundOfStringType = dynamic_cast<NamedProperty<std::string>*>(found->second);
	if (foundOfStringType)
	{
		FloatRange returnVal;
		returnVal.SetFromText(foundOfStringType->m_data.c_str());
		return returnVal;
	}

	return defaultValue;
}

//--------------------------------------------------------------------------------------------
bool NamedProperties::GetValue(std::string const& key, bool defaultValue) const
{
	auto found = m_properties.find(key);
	if (found == m_properties.end())
		return defaultValue;

	NamedProperty<bool>* foundOfFloatRangeType = dynamic_cast<NamedProperty<bool>*>(found->second);
	if (foundOfFloatRangeType)
		return foundOfFloatRangeType->m_data;

	NamedProperty<std::string>* foundOfStringType = dynamic_cast<NamedProperty<std::string>*>(found->second);
	if (foundOfStringType)
	{
		std::string& valueAsString = foundOfStringType->m_data;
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
void NamedProperties::SetValue(std::string const& key, char const* value)
{
	auto found = m_properties.find(key);
	if (found == m_properties.end())
	{
		NamedProperty<std::string>* stringProperty = new NamedProperty<std::string>(value);
		m_properties[key] = stringProperty;
		return;
	}

	NamedProperty<std::string>* foundProperty = dynamic_cast<NamedProperty<std::string>*>(found->second);
	if (foundProperty)
	{
		//of the right type, replace the value there
		foundProperty->m_data = value;
	}
	else
	{
		delete found->second;
		found->second = new NamedProperty<std::string>(value);
	}
}

