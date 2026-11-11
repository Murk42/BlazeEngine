#pragma once
#include "BlazeEngine/Core/Type/FunctionTraits.h"
#include "BlazeEngine/Core/Event/EventHandlerData.h"
#include <memory>
#include <functional>

namespace Blaze
{	
	template<typename ... Args>
	class BLAZE_API EventDispatcher
	{
	public:
		class Subscription;

		using Arguments = TypeGroup<Args...>;

		EventDispatcher() = default;
		EventDispatcher(const EventDispatcher& other) = delete;
		EventDispatcher(EventDispatcher&& other) noexcept = default;
		~EventDispatcher() = default;

		Subscription Subscribe(std::function<void(const Args&...)> function);
		template<typename Class>
		Subscription Subscribe(Class* object, MemberFunction<void, Class, const Args&...> function);

		void Call(const Args& ... arguments) const noexcept;

		EventDispatcher& operator=(const EventDispatcher& other) = delete;
		EventDispatcher& operator=(EventDispatcher&& other) noexcept = default;
	private:	
		using ListenerID = uint64;
		static constexpr ListenerID INVALID_ID = std::numeric_limits<ListenerID>::max();

		struct InternalState;

		std::shared_ptr<InternalState> state;
	};	

#define EVENT_SUBSCRIPTION(className, functionName, dispatcher) RemoveCVRef<MemberFunctionPointerTypeArgumentTypes<decltype(&className::functionName)>::First>::Subscription functionName##Subscription = dispatcher.Subscribe(this, &className::functionName);

	template<typename ... Args>
	class BLAZE_API EventDispatcher<Args...>::Subscription
	{
	public:
		Subscription() = default;
		Subscription(const Subscription&) = delete;
		Subscription(Subscription&& other) noexcept;
		~Subscription();

		void Unsubscribe();

		Subscription& operator=(const Subscription&) = delete;
		Subscription& operator=(Subscription&& other) noexcept;
	private:
		std::weak_ptr<InternalState> state;
		ListenerID id;

		Subscription(std::weak_ptr<InternalState> state, ListenerID id);

		friend class EventDispatcher<Args...>;
	};
}

#include "BlazeEngine/Core/Event/EventDispatcherImpl.h"