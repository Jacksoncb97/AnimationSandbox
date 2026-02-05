#include "Engine/Core/JobSystem.hpp"

//--------------------------------------------------------------------------------------------
JobSystem::JobSystem( JobSystemConfig const& config )
	:m_config(config)
{

}

//--------------------------------------------------------------------------------------------
JobSystem::~JobSystem()
{
}

//--------------------------------------------------------------------------------------------
void JobSystem::Startup()
{
	int numThreads = m_config.m_numWorkerThreads;
	for (int i = 0; i < numThreads; i++)
	{
		m_workerThreads.push_back(new JobWorkerThread(this, i));
	}
}

//--------------------------------------------------------------------------------------------
void JobSystem::Shutdown()
{
	//should I just do join here? or signal the threads as quitting?
	for (int i = 0; i < (size_t)m_workerThreads.size(); i++)
	{
		m_workerThreads[i]->m_isQuitting = true; //m_isQuitting is atomic
		m_workerThreads[i]->Join();
		delete m_workerThreads[i];
		m_workerThreads[i] = nullptr;
	}
}

//--------------------------------------------------------------------------------------------
void JobSystem::BeginFrame()
{
}

//--------------------------------------------------------------------------------------------
void JobSystem::EndFrame()
{
}

//--------------------------------------------------------------------------------------------
void JobSystem::ClearAllJobs()
{
	m_queuedJobsMutex.lock();
	m_queuedJobs.clear();
	m_queuedJobsMutex.unlock();

	bool allExecutionFinished = false;
	while (!allExecutionFinished)
	{
		m_executingJobsMutex.lock();
		if (m_executingJobs.empty())
		{
			allExecutionFinished = true;
		}
		m_executingJobsMutex.unlock();
	}

	m_completedJobsMutex.lock();
	for (int i = 0; i < (int)m_completedJobs.size(); i++)
	{
		delete m_completedJobs[i]; //should these be deleted here?
		m_completedJobs[i] = nullptr;
	}
	m_completedJobs.clear();
	m_completedJobsMutex.unlock();
}

//--------------------------------------------------------------------------------------------
Job* JobSystem::ClaimJobToExecute()
{
	//removed job from queued jobs list
	m_queuedJobsMutex.lock();
	Job* jobToExecute = nullptr;
	if (!m_queuedJobs.empty())
	{
		jobToExecute = m_queuedJobs.front();
		m_queuedJobs.pop_front();
	}
	m_queuedJobsMutex.unlock();

	//if we have a job to execute, add to executing jobs list.
	if (jobToExecute)
	{
		m_executingJobsMutex.lock();
		m_executingJobs.push_back(jobToExecute);
		m_executingJobsMutex.unlock();
	}
	return jobToExecute;
}

//--------------------------------------------------------------------------------------------
void JobSystem::QueueNewJob(Job* jobToQueue)
{
	m_queuedJobsMutex.lock();
	m_queuedJobs.push_back(jobToQueue);
	m_queuedJobsMutex.unlock();
}

//--------------------------------------------------------------------------------------------
void JobSystem::HandleJobCompletion(Job* completedJob)
{
	GUARANTEE_OR_DIE(completedJob != nullptr, "Tried to complete a null job!!!!");
	//remomve job from executing jobs list
	m_executingJobsMutex.lock();
	for (int i = 0; i < (int)m_executingJobs.size(); i++)
	{
		Job* job = m_executingJobs[i];
		if (job == completedJob)
		{
			m_executingJobs.erase(m_executingJobs.begin() + i);
			break;
		}
	}
	m_executingJobsMutex.unlock();

	//add job to completed jobs list
	m_completedJobsMutex.lock();
	m_completedJobs.push_back(completedJob);
	m_completedJobsMutex.unlock();
}

//--------------------------------------------------------------------------------------------
Job* JobSystem::RetrieveCompletedJob()
{
	Job* job = nullptr;
	m_completedJobsMutex.lock();
	if (!m_completedJobs.empty())
	{
		job = m_completedJobs.front();
		m_completedJobs.pop_front();
	}
	m_completedJobsMutex.unlock();

	return job;
}
