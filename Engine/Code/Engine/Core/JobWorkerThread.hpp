#pragma once
#include <atomic>
#include <thread>

//--------------------------------------------------------------------------------------------
class JobSystem;


//--------------------------------------------------------------------------------------------
class JobWorkerThread
{
public:
	JobWorkerThread(JobSystem* jobSystem, int workerThreadID);
	~JobWorkerThread();

	void JobWorkerMain(int workerID);
	void Join();

public:
	JobSystem*			m_jobSystem = nullptr;
	std::atomic<bool>	m_isQuitting = false;
	int					m_workderThreadID = -1;
	std::thread*		m_thread = nullptr;
};
