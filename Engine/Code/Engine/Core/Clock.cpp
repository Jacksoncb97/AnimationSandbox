#include "Engine/Core/Clock.hpp"
#include "Engine/Core/Time.hpp"

static Clock g_systemClock;

//--------------------------------------------------------------------------------------------
Clock::Clock()
{
	if (this != &g_systemClock)
	{	
		g_systemClock.AddChild(this);
		m_parent = &g_systemClock;
	}
}

//--------------------------------------------------------------------------------------------
Clock::Clock(Clock& parent)
{
	parent.AddChild(this);
	m_parent = &parent;
}

//--------------------------------------------------------------------------------------------
Clock::~Clock()
{
	if (&g_systemClock == this)
	{
		return;
	}

	if (m_parent != nullptr)
	{
		m_parent->RemoveChild(this);
	}

	for (int childIdx = 0; childIdx != m_children.size(); childIdx++)
	{
		if (m_children[childIdx] != nullptr)
		{
			m_children[childIdx]->SetParent(g_systemClock);
		}
	}
}

//--------------------------------------------------------------------------------------------
void Clock::SetParent(Clock& parent)
{
	if (m_parent != nullptr)
	{
		m_parent->RemoveChild(this);
	}
	parent.AddChild(this);
	m_parent = &parent;
}

//--------------------------------------------------------------------------------------------
void Clock::Pause()
{
	m_isPaused = true;
}

//--------------------------------------------------------------------------------------------
void Clock::UnPause()
{
	m_isPaused = false;
}

//--------------------------------------------------------------------------------------------
void Clock::TogglePause()
{
	m_isPaused = !m_isPaused;
}

//--------------------------------------------------------------------------------------------
void Clock::StepFrame()
{
	m_isPaused = false;
	m_pauseAfterFrame = true;
}

//--------------------------------------------------------------------------------------------
void Clock::SetTimeDilation(double dilationAmount)
{
	m_timeDilation = dilationAmount;
}

//--------------------------------------------------------------------------------------------
void Clock::ResetTime() //#ToDo reset all variables and children clocks too
{
	m_totalTime = 0.0;
	m_frameCount = 0;
	m_timeDilation = 1.f;
}

//--------------------------------------------------------------------------------------------
double Clock::GetDeltaTime() const
{
	return m_deltaTime;
}

//--------------------------------------------------------------------------------------------
double Clock::GetTotalTime() const
{
	return m_totalTime;
}

//--------------------------------------------------------------------------------------------
size_t Clock::GetFrameCount() const
{
	return m_frameCount;
}

//--------------------------------------------------------------------------------------------
bool Clock::IsPaused() const
{
	return m_isPaused;
}

//--------------------------------------------------------------------------------------------
double Clock::GetTimeDilation() const
{
	return m_timeDilation;
}

//--------------------------------------------------------------------------------------------
void Clock::SystemBeginFrame()
{
	g_systemClock.Tick();
}

//--------------------------------------------------------------------------------------------
Clock& Clock::GetSystemClock()
{
	return g_systemClock;
}

//--------------------------------------------------------------------------------------------
void Clock::Tick()
{
	double timeStartFrame = m_lastUpdateTime;
	m_lastUpdateTime = GetCurrentTimeSeconds();
	double deltaSeconds = m_lastUpdateTime - timeStartFrame;

	if(deltaSeconds > 0.1f)
	{
		deltaSeconds = 0.1f;
	}

	Advance(deltaSeconds);
}

//--------------------------------------------------------------------------------------------
void Clock::Advance(double deltaTimeSeconds)
{
	m_deltaTime = deltaTimeSeconds;
	if (m_isPaused)
	{
		m_deltaTime = 0.0;
	}
	else
	{
		m_frameCount++;
	}
	m_deltaTime *= m_timeDilation;
	m_totalTime += m_deltaTime;

	for (int childIdx = 0; childIdx < m_children.size(); childIdx++)
	{
		if (m_children[childIdx] != nullptr)
		{
			m_children[childIdx]->Advance(m_deltaTime);
		}
	}

	if (m_pauseAfterFrame)
	{
		m_isPaused = true;
		m_pauseAfterFrame = false;
	}
}

//--------------------------------------------------------------------------------------------
void Clock::AddChild(Clock* childClock)
{
	m_children.push_back(childClock);
}

//--------------------------------------------------------------------------------------------
void Clock::RemoveChild(Clock* childClock)
{
	for(int childIdx = 0; childIdx < m_children.size(); childIdx++)
	{
		if(m_children[childIdx] == childClock)
		{
			m_children[childIdx] = nullptr;
		}
	}
}
