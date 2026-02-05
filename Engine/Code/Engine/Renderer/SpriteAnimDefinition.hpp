#pragma once

class SpriteSheet;
class SpriteDefinition;

//--------------------------------------------------------------------------------------------
enum class SpriteAnimPlaybackType
{
	ONCE, // for 5 frame anim 0,1,2,3,4,4,4,4,4
	LOOP, // for 5 frame anime 0,1,2,3,4,0,1,2,3
	PINGPONG, // for 5 frame anim 0,1,2,3,4,3,2,1,0,1,2,3,4,3,2,1
};

//--------------------------------------------------------------------------------------------
class SpriteAnimDefinition
{
public:
	SpriteAnimDefinition( SpriteSheet const& spriteSheet, int startSpriteIndex, int endSpriteIndex,
							float durationSeconds, SpriteAnimPlaybackType playBackType=SpriteAnimPlaybackType::LOOP );

	SpriteDefinition const& GetSpriteDefAtTime( float seconds ) const;
	float GetDurationSeconds() const;

private:
	SpriteSheet const&		m_spriteSheet;
	int						m_startSpriteIndex = -1;
	int						m_endSpriteIndex = -1;
	float					m_durationSeconds = 1.f;
	SpriteAnimPlaybackType	m_playbackType = SpriteAnimPlaybackType::LOOP;
};