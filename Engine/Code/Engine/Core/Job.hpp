#pragma once

//--------------------------------------------------------------------------------------------
class Job
{
	friend class JobWorkerThread;

public:
	virtual ~Job() {};
protected:
	Job( int jobType );

private:
	virtual void Execute() = 0; //hard work to be done by the worker thread

private:
	int		m_jobType = 0;
};
