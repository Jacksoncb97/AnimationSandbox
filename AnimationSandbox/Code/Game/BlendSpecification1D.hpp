#pragma once
#include "Engine/Core/XmlUtils.hpp"
#include "Engine/Core/HashedCaseInsensitiveString.hpp"
#include "Engine/Animation/AnimationClip.hpp"
#include <vector>

//--------------------------------------------------------------------------------------------
class BlendSpecification1D
{
public:
	BlendSpecification1D( XmlElement const& blendSpecElement );

	char const* GetBlendName() const;
	float GetMin();
	float GetMax();

	static void LoadBlendSpecifications( char const* filePath );
	static void Get1DBlendSpecsForMesh(std::vector<BlendSpecification1D*>& outBlendSpecs, HashedCaseInsensitiveString meshName);
	static BlendSpecification1D* FindSpec(HashedCaseInsensitiveString specName);

	void SyncClips(std::vector<AnimationClip*>& clips, float blendParameter);

public:
	float m_defaultValue = 0.f;
	float m_minValue = 0.f;
	float m_maxValue = 0.f;
	HashedCaseInsensitiveString m_name;
	HashedCaseInsensitiveString m_meshName;
	HashedCaseInsensitiveString m_blendParameterName;
	std::vector<HashedCaseInsensitiveString> m_anims;
	std::vector<float> m_blendPositions;
	std::vector<bool> m_syncFlags;

private:
	static std::vector<BlendSpecification1D> s_blendSpecs;
};
