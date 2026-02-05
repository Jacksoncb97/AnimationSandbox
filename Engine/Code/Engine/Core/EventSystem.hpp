#pragma once
#include "Engine/Core/HashedCaseInsensitiveString.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Core/EventSubscription.hpp"
#include <mutex>
#include <map>

//--------------------------------------------------------------------------------------------
typedef std::vector<EventSubscription*> SubscriptionList;

//--------------------------------------------------------------------------------------------
struct EventSystemConfig
{

};

//--------------------------------------------------------------------------------------------
class EventSystem
{
public:
	EventSystem( EventSystemConfig const& config );
	~EventSystem();
	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();

	void FireEvent( std::string const& eventName, EventArgs& args );
	void FireEvent( std:: string const& eventName );

	void SubscribeEventCallbackFunction( std::string const& eventName, EventCallbackFunction functionPtr );
	void UnsubscribeEventCallbackFunction( std::string const& eventName, EventCallbackFunction functionPtr );

	template <typename T_ObjectType>
	void SubscribeMethodCallback(std::string const& eventName, T_ObjectType& object, bool (T_ObjectType::*funcPtr)(EventArgs&));

	template<typename T_ObjectType>
	void UnsubscribeMethodCallback(std::string const& eventName, T_ObjectType& object, bool (T_ObjectType::*funcPtr)(EventArgs&));

	template<typename T_ObjectType>
	void UnsubscribeAllMethodsForObject(T_ObjectType& object);

	void GetRegisteredEventNames( std::vector<std::string>& outNames ) const;

protected:
	EventSystemConfig							m_config;
	std::map< HashedCaseInsensitiveString, SubscriptionList >	m_subscriptionListByEventName;
	mutable std::mutex							m_subscriptionListMutex;
};

//--------------------------------------------------------------------------------------------
template <typename T_ObjectType>
void EventSystem::SubscribeMethodCallback(std::string const& eventName, T_ObjectType& object, bool (T_ObjectType::* funcPtr)(EventArgs&))
{
	m_subscriptionListMutex.lock();
	SubscriptionList& eventSubscriptionList = m_subscriptionListByEventName[eventName];
	//#Todo check if this object/method pair are already subscribed to this event
	MethodEventSubscription<T_ObjectType>* newMethodEvent = new MethodEventSubscription<T_ObjectType>(object, funcPtr);

	eventSubscriptionList.push_back(newMethodEvent);
	m_subscriptionListMutex.unlock();
}

//--------------------------------------------------------------------------------------------
template<typename T_ObjectType>
void EventSystem::UnsubscribeMethodCallback(std::string const& eventName, T_ObjectType& object, bool (T_ObjectType::* funcPtr)(EventArgs&))
{
	m_subscriptionListMutex.lock();

	//see if we have anything subscribed for this event name
	auto found = m_subscriptionListByEventName.find(eventName);
	if (found == m_subscriptionListByEventName.end())
	{
		m_subscriptionListMutex.unlock();
		return;
	}

	//we found a list of subscribers, loop through and try to find the one we want
	SubscriptionList& subscriptionList = found->second;
	for (int subIndex = 0; subIndex < (int)subscriptionList.size(); subIndex++)
	{
		EventSubscription*& subscription = subscriptionList[subIndex];
		MethodEventSubscription<T_ObjectType>* subscriptionForType = dynamic_cast<MethodEventSubscription<T_ObjectType>* >(subscription);
		if (!subscriptionForType)
			continue;
		
		//we found the one we want, erase it fro mthe subscription list
		if (&subscriptionForType->m_object == &object && subscriptionForType->m_methodFunc == funcPtr)
		{
			delete subscription;
			subscriptionList.erase(subscriptionList.begin() + subIndex);
			break;
		}
	}

	m_subscriptionListMutex.unlock();
}

//--------------------------------------------------------------------------------------------
template<typename T_ObjectType>
void EventSystem::UnsubscribeAllMethodsForObject(T_ObjectType& object)
{
	m_subscriptionListMutex.lock();
	
	for (auto iter = m_subscriptionListByEventName.begin(); iter != m_subscriptionListByEventName.end(); iter++)
	{

		SubscriptionList& subList = iter->second;

		for (int subIndex = 0; subIndex < (int)subList.size(); subIndex++)
		{
			EventSubscription*& subscription = subList[subIndex];
			MethodEventSubscription<T_ObjectType>* subscriptionForType = dynamic_cast<MethodEventSubscription<T_ObjectType>* >(subscription);

			if (!subscriptionForType)
				continue;

			if (&subscriptionForType->m_object == &object)
			{
				delete subscription;
				subList.erase(subList.begin() + subIndex);
				subIndex--;
			}
		}

	}

	m_subscriptionListMutex.unlock();
}

//--------------------------------------------------------------------------------------------
// global-namespace helper functions; these forward to "the" event system, if it exists
//
void SubscribeEventCallbackFunction( std::string const& eventName, EventCallbackFunction functionPtr );
void UnsubscribeEventCallbackFunction(std::string const& eventName, EventCallbackFunction functionPtr);
void FireEvent(std::string const& eventName, EventArgs& args);
void FireEvent(std:: string const& eventName);
