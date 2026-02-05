#pragma once
#include "Engine/Core/Job.hpp"
#include "Engine/Core/JobWorkerThread.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include <deque>
#include <mutex>

//--------------------------------------------------------------------------------------------
struct JobSystemConfig
{
	unsigned int m_numWorkerThreads = 0;
};

//--------------------------------------------------------------------------------------------
class JobSystem
{
public:
	JobSystem( JobSystemConfig const& config );
	~JobSystem();

	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();

	void ClearAllJobs();

	Job* ClaimJobToExecute();
	void QueueNewJob(Job* jobToQueue);
	void HandleJobCompletion(Job* completedJob);
	Job* RetrieveCompletedJob();

private:
	JobSystemConfig m_config;

	std::vector<JobWorkerThread*> m_workerThreads;

	std::deque<Job*>	m_queuedJobs;
	std::mutex			m_queuedJobsMutex;

	std::vector<Job*>	m_executingJobs;
	std::mutex			m_executingJobsMutex;

	std::deque<Job*>	m_completedJobs;
	std::mutex			m_completedJobsMutex;
};
