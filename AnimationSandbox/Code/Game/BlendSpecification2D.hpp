#pragma once
#include "Engine/Core/XmlUtils.hpp"
#include "Engine/Core/HashedCaseInsensitiveString.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/FloatRange.hpp"
#include "Engine/Math/Triangle.hpp"
#include "Engine/Animation/AnimationClip.hpp"
#include <vector>

//--------------------------------------------------------------------------------------------
class BlendSpecification2D
{
public:
	BlendSpecification2D( XmlElement const& blendSpecElement );

	char const* GetParam1Name() const;
	char const* GetParam2Name() const;

	float GetParam1Min() const;
	float GetParam1Max() const;
	float GetParam2Min() const;
	float GetParam2Max() const;

	void SyncClips(std::vector<AnimationClip*>& clips, Vec2 blendParam);

	static BlendSpecification2D* FindSpec( char const* specName);

	static void LoadBlendSpecifications( char const* filePath );
	static void Get2DBlendSpecsForMesh( std::vector<BlendSpecification2D*>& outBlendSpecs, HashedCaseInsensitiveString meshName );

public:
	Vec2 m_defaultValue = Vec2::ZERO;
	FloatRange m_param1Range;
	FloatRange m_param2Range;
	HashedCaseInsensitiveString m_name;
	HashedCaseInsensitiveString m_meshName;
	HashedCaseInsensitiveString m_param1Name;
	HashedCaseInsensitiveString m_param2Name;
	std::vector<HashedCaseInsensitiveString> m_anims;
	std::vector<Vec2> m_blendPositions;
	std::vector<bool> m_syncFlags;

private:
	std::vector<float> m_xVals;
	std::vector<float> m_yVals;
	std::vector<Triangle> m_triangulation;

private:
	static std::vector<BlendSpecification2D> s_blendSpecs;
};
