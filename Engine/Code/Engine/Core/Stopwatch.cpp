#include "Engine/Core/Stopwatch.hpp"
#include "Engine/Core/Clock.hpp"
#include "Engine/Math/MathUtils.hpp"

//--------------------------------------------------------------------------------------------
Stopwatch::Stopwatch()
{
	m_clock = &Clock::GetSystemClock();
	m_duration = 0.0;
}

//--------------------------------------------------------------------------------------------
Stopwatch::Stopwatch(double duration)
{
	m_clock = &Clock::GetSystemClock();
	Start(duration);
}

//--------------------------------------------------------------------------------------------
Stopwatch::Stopwatch(Clock const* clock,double duration)
{
	Start(clock, duration);
}

//--------------------------------------------------------------------------------------------
void Stopwatch::Start(double duration)
{
	m_duration = duration;
	m_startTime = m_clock->GetTotalTime();
}

//--------------------------------------------------------------------------------------------
void Stopwatch::Start(Clock const* clock, double duration)
{
	m_clock = clock;
	m_duration = duration;
	m_startTime = clock->GetTotalTime();
}

//--------------------------------------------------------------------------------------------
void Stopwatch::Restart()
{
	m_startTime = m_clock->GetTotalTime();
}

//--------------------------------------------------------------------------------------------
void Stopwatch::Stop()
{
	m_duration = 0.0;
}

//--------------------------------------------------------------------------------------------
void Stopwatch::Pause()
{
	m_startTime = -GetElapsedTime();
}

//--------------------------------------------------------------------------------------------
void Stopwatch::Resume()
{
	if (IsPaused())
	{
		m_startTime = m_startTime + m_clock->GetTotalTime();
	}
}

//--------------------------------------------------------------------------------------------
double Stopwatch::GetElapsedTime() const
{
	//if stopped, return 0;
	if ( IsStopped() )
	{
		return 0.0;
	}

	//if paused return the elapsed time at which the stopwatch was paused
	if ( IsPaused() )
	{
		return -m_startTime;
	}

	return m_clock->GetTotalTime() - m_startTime;
}

//--------------------------------------------------------------------------------------------
double Stopwatch::GetRemmaingTime() const
{
	if (IsStopped())
	{
		return m_duration;
	}
	//#ToDo figure out what to return when paused.
	return m_duration - GetElapsedTime();
}

//--------------------------------------------------------------------------------------------
float Stopwatch::GetElapsedFraction() const
{
	float elapsedFraction = GetFractionWithin( (float)m_startTime, (float)m_startTime + (float)m_duration, (float)m_startTime + (float)GetElapsedTime() );
	return Clamp(elapsedFraction, 0.f, 1.f);
}

//--------------------------------------------------------------------------------------------
bool Stopwatch::IsStopped() const
{
	if ( m_duration == 0.0 )
	{
		return true;
	}
	else
	{
		return false;
	}
}

//--------------------------------------------------------------------------------------------
bool Stopwatch::IsPaused() const
{
	 return m_startTime < 0.0;
}

//--------------------------------------------------------------------------------------------
bool Stopwatch::HasDurationElapsed() const
{
	if (IsStopped())
	{
		return false;
	}

	if ( GetElapsedTime() < m_duration )
	{
		return false;
	}
	else
	{
		return true;
	}
}

//--------------------------------------------------------------------------------------------
bool Stopwatch::CheckDurationElapsedAndDecrement()
{
	bool hasDurationElapsed = HasDurationElapsed();

	if (hasDurationElapsed)
	{
		m_startTime += m_duration;
	}

	return hasDurationElapsed;
}

