#include "Engine/Core/EventSubscription.hpp"
#include "Engine/Core/EventSystem.hpp"
#include "Engine/Core/EngineCommon.hpp"

//--------------------------------------------------------------------------------------------
FunctionEventSubscription::FunctionEventSubscription(EventCallbackFunction funcPtr)
{
	m_funcPtr = funcPtr;
}

//--------------------------------------------------------------------------------------------
bool FunctionEventSubscription::Execute(EventArgs& args)
{
	return m_funcPtr(args);
}

//--------------------------------------------------------------------------------------------
EventRecipient::~EventRecipient()
{
	g_theEventSystem->UnsubscribeAllMethodsForObject(*this);
}
