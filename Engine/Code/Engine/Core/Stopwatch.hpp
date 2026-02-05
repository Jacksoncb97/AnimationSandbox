#pragma once
class Clock;

//--------------------------------------------------------------------------------------------
class Stopwatch
{
public:
	Stopwatch();
	explicit Stopwatch( double duration );
	Stopwatch( Clock const* clock, double duration );

	void	Start( double duration );
	void	Start( Clock const* clock, double duration );

	void	Restart();
	void	Stop();
	void	Pause();
	void	Resume();

	double	GetElapsedTime() const;
	double  GetRemmaingTime() const;
	float	GetElapsedFraction() const;
	bool	IsStopped() const;
	bool	IsPaused() const;
	bool	HasDurationElapsed() const;

	bool	CheckDurationElapsedAndDecrement();

public:
	Clock const*	m_clock = nullptr;
	double			m_startTime = 0.0;
	double			m_duration = 0.0;
};
