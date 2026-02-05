#include "Engine/Math/FloatRange.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Math/RandomNumberGenerator.hpp"

//--------------------------------------------------------------------------------------------
FloatRange const FloatRange::ZERO = FloatRange(0.f, 0.f);
FloatRange const FloatRange::ONE =  FloatRange(1.f,1.f);
FloatRange const FloatRange::ZERO_TO_ONE = FloatRange(0.f, 1.f);

FloatRange::FloatRange(FloatRange const& copyFrom)
{
	m_min = copyFrom.m_min;
	m_max = copyFrom.m_max;
}

FloatRange::FloatRange(float min,float max)
{
	m_min = min;
	m_max = max;
}

bool FloatRange::IsOnRange(float value) const
{
	return value >= m_min && value <= m_max;
}

//--------------------------------------------------------------------------------------------
bool FloatRange::IsWithinRange(float value) const
{
	return value > m_min && value < m_max;
}

bool FloatRange::IsOverlappingWith(FloatRange comparisonRange) const
{
	if (comparisonRange == *this) //#ToDo consider re-writing this function -- not clear if this is correct
	{
		return true;
	}
	bool comparisonRangeIsOnRange = IsWithinRange(comparisonRange.m_min) || IsWithinRange(comparisonRange.m_max);
	bool myRangeIsOn = comparisonRange.IsWithinRange(m_min) || comparisonRange.IsWithinRange(m_max);
	return comparisonRangeIsOnRange || myRangeIsOn;
}

//--------------------------------------------------------------------------------------------
float FloatRange::GetRandomValueInRange() const
{
	RandomNumberGenerator rng;
	return rng.RollRandomFloatInRange( m_min, m_max );
}

//--------------------------------------------------------------------------------------------
void FloatRange::SetFromText(char const* text)
{
	Strings rangeValues = SplitStringOnDelimiter(text, '~');
	if (rangeValues.size() != 2)
	{
		ERROR_RECOVERABLE("WARNING: set from text -- invalid format for floatrange");		
		return;
	}
	m_min = static_cast<float>(atof(rangeValues[0].c_str()));
	m_max = static_cast<float>(atof(rangeValues[1].c_str()));
}

//--------------------------------------------------------------------------------------------
bool FloatRange::operator==(FloatRange const& comparisonRange)
{
	return (m_min == comparisonRange.m_min) && (m_max == comparisonRange.m_max);
}

bool FloatRange::operator!=(FloatRange const& comparisonRange)
{
	return (m_min != comparisonRange.m_min) || (m_max != comparisonRange.m_max);
}

void FloatRange::operator=(FloatRange const& copyFrom)
{
	m_min = copyFrom.m_min;
	m_max = copyFrom.m_max;
}

