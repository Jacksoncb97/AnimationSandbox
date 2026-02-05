#include "Engine/Math/IntRange.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Math/RandomNumberGenerator.hpp"

//--------------------------------------------------------------------------------------------
IntRange const IntRange::ZERO = IntRange(0,0);
IntRange const IntRange::ONE = IntRange(0,0);
IntRange const IntRange::ZERO_TO_ONE = IntRange(0,1);

IntRange::IntRange(IntRange const& copyRange)
{
	m_min = copyRange.m_min;
	m_max = copyRange.m_max;
}

IntRange::IntRange(int min,int max)
{
	m_min = min;
	m_max = max;
}

//--------------------------------------------------------------------------------------------
void IntRange::SetFromText(char const* text)
{
	Strings rangeVals = SplitStringOnDelimiter(text, '~');
	if (rangeVals.size() != 2)
	{
		ERROR_RECOVERABLE("WARNING: set from text -- invalid format for floatrange");
		return;
	}

	m_min = atoi( rangeVals[0].c_str() );
	m_max = atoi( rangeVals[1].c_str() );
}

bool IntRange::IsOnRange(int value) const
{
	return (value >= m_min) && (value <= m_max);
}

bool IntRange::IsOverlappingWith(IntRange const& comparisonRange) const
{
	bool comparisonRangeIsOnRange = IsOnRange(comparisonRange.m_min) || IsOnRange(comparisonRange.m_max);
	bool myRangeIsOn = comparisonRange.IsOnRange(m_min) || comparisonRange.IsOnRange(m_max);
	return comparisonRangeIsOnRange || myRangeIsOn;
}

//--------------------------------------------------------------------------------------------
int IntRange::GetRandomValueInRange() const
{
	RandomNumberGenerator rng;
	return rng.RollRandomIntInRange(m_min, m_max);
}

//--------------------------------------------------------------------------------------------
bool IntRange::operator!=(IntRange const& comparisonRange)
{
	return (m_min != comparisonRange.m_min) || (m_max != comparisonRange.m_max);
}

bool IntRange::operator==(IntRange const& comparisonRange)
{
	return (m_min == comparisonRange.m_min) && (m_max == comparisonRange.m_max);
}

void IntRange::operator=(IntRange const& copyRange)
{
	m_min = copyRange.m_min;
	m_max = copyRange.m_max;
}

