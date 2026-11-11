#pragma once
#include "BlazeEngine/Core/Event/EventDispatcher.h"

namespace Blaze
{
	template<typename T>
	struct Event
	{
		using Dispatcher = EventDispatcher<T>;
		using Subscription = EventDispatcher<T>::Subscription;
	};
}