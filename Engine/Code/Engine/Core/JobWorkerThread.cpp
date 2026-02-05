#include "Engine/Core/JobWorkerThread.hpp"
#include "Engine/Core/JobSystem.hpp"

//--------------------------------------------------------------------------------------------
JobWorkerThread::JobWorkerThread(JobSystem* jobSystem, int workerThreadID)
	:m_jobSystem(jobSystem)
	,m_workderThreadID(workerThreadID)
{
	m_thread = new std::thread( &JobWorkerThread::JobWorkerMain, this, m_workderThreadID );
}

//--------------------------------------------------------------------------------------------
JobWorkerThread::~JobWorkerThread()
{
	//do I really need to delete the thread?
	delete m_thread;
	m_thread = nullptr;
}

void JobWorkerThread::JobWorkerMain(int workerID)
{
	UNUSED(workerID);
	while (!m_isQuitting)
	{
		Job* jobToExecute = m_jobSystem->ClaimJobToExecute();
		if (jobToExecute)
		{
			jobToExecute->Execute();
			m_jobSystem->HandleJobCompletion(jobToExecute);
		}
		else
		{
			std::this_thread::yield();
		}
	}
}

//--------------------------------------------------------------------------------------------
void JobWorkerThread::Join()
{
	m_thread->join();
}
