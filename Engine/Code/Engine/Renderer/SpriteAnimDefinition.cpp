#include "Engine/Renderer/SpriteAnimDefinition.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Renderer/SpriteSheet.hpp"

//--------------------------------------------------------------------------------------------
SpriteAnimDefinition::SpriteAnimDefinition(SpriteSheet const& spriteSheet, int startSpriteIndex, int endSpriteIndex, 
						float durationSeconds, SpriteAnimPlaybackType playBackType/*=SpriteAnimPlaybackType::LOOP */)
	: m_spriteSheet( spriteSheet )
	, m_startSpriteIndex( startSpriteIndex )
	, m_endSpriteIndex( endSpriteIndex )
	, m_durationSeconds( durationSeconds )
	, m_playbackType( playBackType )
{

}

//--------------------------------------------------------------------------------------------
SpriteDefinition const& SpriteAnimDefinition::GetSpriteDefAtTime(float seconds) const
{
	float fractionIntoAnim = seconds / m_durationSeconds;
	int numFramesInAnim = 1 + m_endSpriteIndex - m_startSpriteIndex;

	//#ToDo Make this a private function call
	if ( m_playbackType == SpriteAnimPlaybackType::ONCE )
	{
		int frameOfAnim = RoundDownToInt(fractionIntoAnim * numFramesInAnim);
		int spriteIndex;
		if ( frameOfAnim >= numFramesInAnim )
		{
			spriteIndex = m_startSpriteIndex + numFramesInAnim - 1;
		}
		else
		{
			spriteIndex = m_startSpriteIndex + frameOfAnim;
		}
		return m_spriteSheet.GetSpriteDef(spriteIndex);
	}

	//#ToDo break these into separate functions
	if ( m_playbackType == SpriteAnimPlaybackType::LOOP )
	{
		int frameOfAnim = RoundDownToInt( fractionIntoAnim * numFramesInAnim );
		int spriteIndex = m_startSpriteIndex + frameOfAnim % numFramesInAnim;
		return m_spriteSheet.GetSpriteDef( spriteIndex );
	}

	if ( m_playbackType == SpriteAnimPlaybackType::PINGPONG)
	{
		numFramesInAnim = 2 * numFramesInAnim - 2;
		int frameOfAnim = RoundDownToInt( fractionIntoAnim * numFramesInAnim );
		int spriteIndex = frameOfAnim % numFramesInAnim;


		if ( spriteIndex >= (1 + m_endSpriteIndex - m_startSpriteIndex) )
		{
			spriteIndex = numFramesInAnim - spriteIndex;
		}

		spriteIndex += m_startSpriteIndex;

		return m_spriteSheet.GetSpriteDef( spriteIndex );
	}

	return m_spriteSheet.GetSpriteDef(0);
}

//--------------------------------------------------------------------------------------------
float SpriteAnimDefinition::GetDurationSeconds() const
{
	return m_durationSeconds;
}
