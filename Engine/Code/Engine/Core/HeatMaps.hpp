#pragma once
#include "Engine/Math/IntVec2.hpp"
#include <vector>

//--------------------------------------------------------------------------------------------
class TileHeatMap
{
public:
	TileHeatMap() {};
	explicit TileHeatMap(IntVec2 const& dimensions);
	//For now, only have a single target position
	//and assume binary map is 0 for nonsolid 1 for solid
	void PopulateDistanceField( TileHeatMap const& solidMap, IntVec2 const& refernceCoords, float solidHeat);
	void UpdateDistanceFieldWithNewTarget(TileHeatMap const& solidMap, IntVec2 const& referenceCoords);

	//TODO
	//PopulateDistanceField(TileHeatMap const& solidMap, std::vector<IntVec2> const& goalPositions,
	//							float (floatrange) solidThrestholdValue)
	void SetAllValues( float value );
	void SetHeatValueAtCoords( IntVec2 tileCoords, float newValue );
	void AddToHeatValueAtCoords( IntVec2 tileCoords, float valueToAdd );
	void ClearMapAndSetDimensions( IntVec2 dimensions );

	float GetHeatValueAtCoords( IntVec2 tileCoords ) const;
	float GetHighestValueLessThan( float maxHeatToConsiderExclusive ) const;
	IntVec2 FindNextDownhillTarget( IntVec2 const& referenceCoords ) const;
	IntVec2 GetDimensions() const;

private:
	void SpreadHeatOutward(TileHeatMap const& solidMap);
	int GetIndexForCoords( IntVec2 tileCoords ) const;
	bool IsValid(IntVec2 tileCoords);

private:
	std::vector<float> m_heatValues;
	IntVec2 m_dimensions = IntVec2::ZERO;
};
