#include "Engine/Core/HeatMaps.hpp"

//--------------------------------------------------------------------------------------------
TileHeatMap::TileHeatMap(IntVec2 const& dimensions)
{
	m_heatValues.resize((size_t)dimensions.x * (size_t)dimensions.y);
	m_dimensions = dimensions;
}

//--------------------------------------------------------------------------------------------
void TileHeatMap::PopulateDistanceField(TileHeatMap const& solidMap, IntVec2 const& refernceCoords, float solidHeat)
{
	SetAllValues(solidHeat);
	SetHeatValueAtCoords(refernceCoords, 0.f);

	SpreadHeatOutward(solidMap);
}

//--------------------------------------------------------------------------------------------
void TileHeatMap::UpdateDistanceFieldWithNewTarget(TileHeatMap const& solidMap, IntVec2 const& referenceCoords)
{
	SetHeatValueAtCoords(referenceCoords, 0.f);
	SpreadHeatOutward(solidMap);
}

//--------------------------------------------------------------------------------------------
void TileHeatMap::SpreadHeatOutward(TileHeatMap const& solidMap)
{
	bool isSpreading = true;
	while (isSpreading)
	{
		isSpreading = false;
		for (int y = 0; y < m_dimensions.y; y++)
		{
			for (int x = 0; x < m_dimensions.x; x++)
			{
				IntVec2 currentCoords(x, y);
				float refHeat = GetHeatValueAtCoords(currentCoords);
				float newHeat = refHeat + 1.f;

				IntVec2 northNeighbor = currentCoords + IntVec2::UP;
				IntVec2 southNeighbor = currentCoords + IntVec2::DOWN;
				IntVec2 eastNeighbor = currentCoords + IntVec2::RIGHT;
				IntVec2 westNeighbor = currentCoords + IntVec2::LEFT;

				if (IsValid(northNeighbor) && GetHeatValueAtCoords(northNeighbor) > newHeat && (solidMap.GetHeatValueAtCoords(northNeighbor) != 1.f))
				{
					SetHeatValueAtCoords(northNeighbor, newHeat);
					isSpreading = true;
				}

				if (IsValid(southNeighbor) && GetHeatValueAtCoords(southNeighbor) > newHeat && (solidMap.GetHeatValueAtCoords(southNeighbor) != 1.f))
				{
					SetHeatValueAtCoords(southNeighbor, newHeat);
					isSpreading = true;
				}

				if ( IsValid(eastNeighbor) && GetHeatValueAtCoords(eastNeighbor) > newHeat && (solidMap.GetHeatValueAtCoords(eastNeighbor) != 1.f))
				{
					SetHeatValueAtCoords(eastNeighbor, newHeat);
					isSpreading = true;
				}

				if ( IsValid(westNeighbor) && GetHeatValueAtCoords(westNeighbor) > newHeat && (solidMap.GetHeatValueAtCoords(westNeighbor) != 1.f))
				{
					SetHeatValueAtCoords(westNeighbor, newHeat);
					isSpreading = true;
				}
			}
		}
	}
}

//--------------------------------------------------------------------------------------------
void TileHeatMap::SetAllValues(float value)
{
	for (int tileIdx = 0; tileIdx < (int)m_heatValues.size(); tileIdx++)
	{
		m_heatValues[tileIdx] = value;
	}
}

void TileHeatMap::SetHeatValueAtCoords(IntVec2 tileCoords, float newValue)
{
	int tileIdx = GetIndexForCoords( tileCoords );
	m_heatValues[tileIdx] = newValue;
}

//--------------------------------------------------------------------------------------------
void TileHeatMap::AddToHeatValueAtCoords(IntVec2 tileCoords, float valueToAdd)
{
	int tileIdx = GetIndexForCoords( tileCoords );
	m_heatValues[tileIdx] += valueToAdd;
}

//--------------------------------------------------------------------------------------------
void TileHeatMap::ClearMapAndSetDimensions(IntVec2 dimensions)
{
	m_heatValues.clear();
	m_dimensions = dimensions;
	m_heatValues.resize( size_t(dimensions.x) * size_t(dimensions.y) );
}

//--------------------------------------------------------------------------------------------
float TileHeatMap::GetHeatValueAtCoords(IntVec2 tileCoords) const
{
	int tileIdx = GetIndexForCoords( tileCoords );
	return m_heatValues[tileIdx];
}

//--------------------------------------------------------------------------------------------
float TileHeatMap::GetHighestValueLessThan(float maxHeatToConsider) const
{
	float highestHeat = 0.f;
	for (int tileIdx = 0; tileIdx < (int)m_heatValues.size(); tileIdx++)
	{
		float currentHeat = m_heatValues[tileIdx];
		if ( currentHeat > highestHeat && currentHeat < maxHeatToConsider )
		{
			highestHeat = currentHeat;
		}
	}

	return highestHeat;
}

//--------------------------------------------------------------------------------------------
//#ToDo: review -- not sure if this should be in Engine 
IntVec2 TileHeatMap::FindNextDownhillTarget(IntVec2 const& referenceCoords) const
{
	float referenceHeat = GetHeatValueAtCoords(referenceCoords);

	IntVec2 leftCoords = referenceCoords - IntVec2(1, 0);
	IntVec2 rightCoords = referenceCoords + IntVec2(1, 0);
	IntVec2 topCoords = referenceCoords + IntVec2(0, 1);
	IntVec2 bottomCoords = referenceCoords - IntVec2(0,1);

	if (leftCoords.x >= 0 && GetHeatValueAtCoords(leftCoords) == referenceHeat - 1.f)
	{
		return leftCoords;
	}
	if (rightCoords.x < m_dimensions.x && GetHeatValueAtCoords(rightCoords) == referenceHeat - 1.f)
	{
		return rightCoords;
	}
	if (topCoords.y < m_dimensions.y && GetHeatValueAtCoords(topCoords) == referenceHeat - 1.f)
	{
		return topCoords;
	}
	if (bottomCoords.y >= 0 && GetHeatValueAtCoords(bottomCoords) == referenceHeat - 1.f)
	{
		return bottomCoords;
	}

	return referenceCoords;
}

//--------------------------------------------------------------------------------------------
IntVec2 TileHeatMap::GetDimensions() const
{
	return m_dimensions;
}

//--------------------------------------------------------------------------------------------
int TileHeatMap::GetIndexForCoords(IntVec2 tileCoords) const
{
	return tileCoords.x + (tileCoords.y * m_dimensions.x);
}

//--------------------------------------------------------------------------------------------
bool TileHeatMap::IsValid(IntVec2 tileCoords)
{
	bool xValid = tileCoords.x >= 0 && tileCoords.x < m_dimensions.x;
	bool yValid = tileCoords.y >= 0 && tileCoords.y < m_dimensions.y;

	return xValid && yValid;
}
