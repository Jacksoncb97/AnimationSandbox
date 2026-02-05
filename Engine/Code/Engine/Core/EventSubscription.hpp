#pragma once
#include "Engine/Core/NamedProperties.hpp"

//--------------------------------------------------------------------------------------------
typedef NamedProperties EventArgs;
//C++ type def for "any function which takes a (mutable) event args by referecne and returns a bool
typedef bool (*EventCallbackFunction)(EventArgs& args);

//--------------------------------------------------------------------------------------------
// 
// Abstract base class which automatically unsubscribes the derived class from events in
// its destructor
//--------------------------------------------------------------------------------------------
class EventRecipient
{
public:
	EventRecipient() {};
	virtual ~EventRecipient();
};

//--------------------------------------------------------------------------------------------
// 
// Abstract base class used for containers to point to derived classes
// 
//--------------------------------------------------------------------------------------------
class EventSubscription
{
public:
	EventSubscription() = default;
	virtual ~EventSubscription() = default;

	virtual bool Execute(EventArgs& args) = 0;
};

//--------------------------------------------------------------------------------------------
// 
// class for functions that are subscribed to the event system
// 
//--------------------------------------------------------------------------------------------
class FunctionEventSubscription : public EventSubscription
{
public:
	FunctionEventSubscription(EventCallbackFunction funcPtr);
	virtual ~FunctionEventSubscription() {};

	virtual bool Execute(EventArgs& args) override;

public:
	EventCallbackFunction m_funcPtr = nullptr;
};

//--------------------------------------------------------------------------------------------
// 
// class for object method event subscriptions
// 
//--------------------------------------------------------------------------------------------
template <typename T_ObjectType>
class MethodEventSubscription : public EventSubscription
{
	typedef bool (T_ObjectType::*MethodCallback)(EventArgs&);
public:
	MethodEventSubscription(T_ObjectType& object, MethodCallback methodFunc);
	virtual ~MethodEventSubscription() {};


	virtual bool Execute(EventArgs& args) override;

public:
	T_ObjectType& m_object;
	MethodCallback m_methodFunc;
};

//--------------------------------------------------------------------------------------------
template <typename T_ObjectType>
bool MethodEventSubscription<T_ObjectType>::Execute(EventArgs& args)
{
	return (m_object.*m_methodFunc)(args);
}

//--------------------------------------------------------------------------------------------
template <typename T_ObjectType>
MethodEventSubscription<T_ObjectType>::MethodEventSubscription(T_ObjectType& object, MethodCallback methodFunc)
	:m_object(object)
{
	m_methodFunc = methodFunc;
}
