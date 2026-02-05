#include "Engine/Core/EventSystem.hpp"
#include "Engine/Core/NamedStrings.hpp"

//--------------------------------------------------------------------------------------------
EventSystem::EventSystem(EventSystemConfig const& config)
	: m_config(config)
{

}

//--------------------------------------------------------------------------------------------
EventSystem::~EventSystem()
{
	m_subscriptionListMutex.lock();

	for (auto iter = m_subscriptionListByEventName.begin(); iter != m_subscriptionListByEventName.end(); iter++)
	{
		SubscriptionList& subscriptionsForName = iter->second;
		for (int subIndex = 0; subIndex < (int)subscriptionsForName.size(); subIndex++)
		{
			delete subscriptionsForName[subIndex];
		}
		subscriptionsForName.clear();
	}
	m_subscriptionListByEventName.clear();

	m_subscriptionListMutex.unlock();
}

//--------------------------------------------------------------------------------------------
void EventSystem::Startup()
{

}

//--------------------------------------------------------------------------------------------
void EventSystem::Shutdown()
{

}

//--------------------------------------------------------------------------------------------
void EventSystem::BeginFrame()
{

}

//--------------------------------------------------------------------------------------------
void EventSystem::EndFrame()
{

}

void EventSystem::SubscribeEventCallbackFunction(std::string const& eventName, EventCallbackFunction functionPtr)
{
	//#ToDo check to see if this function is already subscribed to this given name and handle that case specially?
	FunctionEventSubscription* newEventSubscription = new FunctionEventSubscription(functionPtr);
	m_subscriptionListMutex.lock();
	m_subscriptionListByEventName[eventName].push_back(newEventSubscription);
	m_subscriptionListMutex.unlock();
}

//--------------------------------------------------------------------------------------------
void EventSystem::UnsubscribeEventCallbackFunction(std::string const& eventName, EventCallbackFunction functionPtr)
{
	m_subscriptionListMutex.lock();
	std::map<HashedCaseInsensitiveString,SubscriptionList>::iterator iter = m_subscriptionListByEventName.find(eventName);

	if (iter != m_subscriptionListByEventName.end())
	{
		//#ToDo move this to a private function call?
		SubscriptionList& mySubscriptionList = iter->second;
		for ( int subIndex = 0; subIndex < (int)mySubscriptionList.size(); subIndex++ )
		{
			EventSubscription*& subscription = mySubscriptionList[subIndex];
			FunctionEventSubscription* funcSubscription = dynamic_cast<FunctionEventSubscription*>(subscription);
			if (funcSubscription && funcSubscription->m_funcPtr == functionPtr)
			{
				//#ToDo don't use erase?
				delete subscription;
				mySubscriptionList.erase(mySubscriptionList.begin() + subIndex);
				break;
			}
		}
	}
	m_subscriptionListMutex.unlock();
}

//--------------------------------------------------------------------------------------------
void EventSystem::FireEvent(std::string const& eventName, EventArgs& args)
{
	SubscriptionList mySubscriptionList;

	m_subscriptionListMutex.lock();
	std::map< HashedCaseInsensitiveString, SubscriptionList >::iterator iter = m_subscriptionListByEventName.find(eventName);
	if ( iter != m_subscriptionListByEventName.end() )
	{
		mySubscriptionList = iter->second;
	}
	m_subscriptionListMutex.unlock();


	bool wasConsumed = false;
	for ( int subIndex = 0; subIndex < (int)mySubscriptionList.size(); subIndex++ )
	{
		wasConsumed = mySubscriptionList[subIndex]->Execute(args);
		if (wasConsumed)
		{
			break;
		}
	}
}

//--------------------------------------------------------------------------------------------
void EventSystem::FireEvent(std::string const& eventName)
{
	EventArgs args;
	FireEvent( eventName, args );
}

//--------------------------------------------------------------------------------------------
void EventSystem::GetRegisteredEventNames(std::vector<std::string>& outNames) const
{
	outNames.clear();
	m_subscriptionListMutex.lock();
	std::map< HashedCaseInsensitiveString, SubscriptionList >::const_iterator iter = m_subscriptionListByEventName.begin();

	for ( iter; iter != m_subscriptionListByEventName.end(); iter++ )
	{
		if ( iter->second.size() != 0 )
		{
			outNames.push_back(iter->first.GetCaseSensitiveString());
		}
	}
	m_subscriptionListMutex.unlock();
}

//--------------------------------------------------------------------------------------------
void SubscribeEventCallbackFunction(std::string const& eventName,EventCallbackFunction functionPtr)
{
	//#ToDo throw error if the event system doesn't exist?
	if (g_theEventSystem)
	{
		g_theEventSystem->SubscribeEventCallbackFunction( eventName, functionPtr );
	}
}

//--------------------------------------------------------------------------------------------
void UnsubscribeEventCallbackFunction(std::string const& eventName,EventCallbackFunction functionPtr)
{
	if (g_theEventSystem)
	{
		g_theEventSystem->UnsubscribeEventCallbackFunction( eventName, functionPtr );
	}
}

//--------------------------------------------------------------------------------------------
void FireEvent(std::string const& eventName,EventArgs& args)
{
	if (g_theEventSystem)
	{
		g_theEventSystem->FireEvent(eventName, args);
	}
}

//--------------------------------------------------------------------------------------------
void FireEvent(std:: string const& eventName)
{
	if (g_theEventSystem)
	{
		g_theEventSystem->FireEvent(eventName);
	}
}
