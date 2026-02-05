#pragma once
#include "Engine/Core/HashedCaseInsensitiveString.hpp"
#include <map>

struct Rgba8;
struct Vec2;
struct IntVec2;
struct FloatRange;

//--------------------------------------------------------------------------------------------
// 
// Base class for named property
// 
//--------------------------------------------------------------------------------------------
class NamedPropertyBase
{
public:
	NamedPropertyBase() {};
	virtual ~NamedPropertyBase() {};
};

//--------------------------------------------------------------------------------------------
// 
// Named property class template
// 
//--------------------------------------------------------------------------------------------
template<typename T>
class NamedProperty : public NamedPropertyBase
{
public:
	NamedProperty(T const& data);
	~NamedProperty() {};

public:
	T m_data;
};

//--------------------------------------------------------------------------------------------
template<typename T>
NamedProperty<T>::NamedProperty(T const& data)
	:m_data(data)
{

}

//--------------------------------------------------------------------------------------------
class NamedProperties
{
public:
	NamedProperties() {};
	~NamedProperties();

	template<typename T_ValueType>
	T_ValueType GetValue(std::string const& key, T_ValueType const& defaultValue) const;

	std::string GetValue(std::string const& key, char const* defalutValue) const;
	int			GetValue(std::string const& key, int defaultValue) const;
	bool		GetValue(std::string const& key, bool defaultValue) const;
	float		GetValue(std::string const& key, float defaultValue) const;
	Rgba8		GetValue(std::string const& key, Rgba8 const& defaultValue) const;
	Vec2		GetValue(std::string const& key, Vec2 const& defaultValue) const;
	IntVec2		GetValue(std::string const& key, IntVec2 const& defaultValue) const;
	FloatRange	GetValue(std::string const& key, FloatRange const& defaultValue) const;

	template<typename T_ValueType>
	void SetValue(std::string const& key, T_ValueType const& value);

	void SetValue(std::string const& key, char const* value);

private:
	std::map<HashedCaseInsensitiveString, NamedPropertyBase*> m_properties;
};

//--------------------------------------------------------------------------------------------
template<typename T_ValueType>
T_ValueType NamedProperties::GetValue(std::string const& key, T_ValueType const& defaultValue) const
{
	//if we don't have an entry for this key, return the default value passed in
	auto found = m_properties.find(key);
	if (found == m_properties.end())
	{
		return defaultValue;
	}

	//we have a value for that key, need to make sure it's the right type
	NamedPropertyBase* foundProperty = found->second;
	NamedProperty<T_ValueType>* foundPropertyOfRightType = dynamic_cast< NamedProperty<T_ValueType>* >(foundProperty);

	if (foundPropertyOfRightType)
	{
		return foundPropertyOfRightType->m_data;
	}
	else
	{
		return defaultValue;
	}
}

//--------------------------------------------------------------------------------------------
template<typename T_ValueType>
void NamedProperties::SetValue(std::string const& key, T_ValueType const& value)
{
	auto found = m_properties.find(key);

	//we don't have a value for this key
	if (found == m_properties.end())
	{
		NamedProperty<T_ValueType>* newEntry = new NamedProperty<T_ValueType>(value);
		m_properties[key] = newEntry;
		return;
	}

	//see if the existing entry for the key is of the right type
	NamedPropertyBase* existingEntry = found->second;
	NamedProperty<T_ValueType>* entryAsRightType = dynamic_cast< NamedProperty<T_ValueType>* >(existingEntry);
	//our entry we found is of the right type we are trying to set, update the value of the entry
	if (entryAsRightType)
	{
		entryAsRightType->m_data = value;
		return;
	}
	//entry is not of the right type, we need to delete the current entry and create a new one
	//for that key
	else
	{
		delete found->second;
		found->second = new NamedProperty<T_ValueType>(value);
	}

}
