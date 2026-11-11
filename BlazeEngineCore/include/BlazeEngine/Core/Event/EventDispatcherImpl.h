#pragma once
#include "BlazeEngine/Core/Container/Array.h"
#include "BlazeEngine/Core/Debug/Logger.h"

namespace Blaze
{
	

	template <typename ... Args>
	struct EventDispatcher<Args...>::InternalState
	{
		struct ListenerData
		{
			ListenerID id;
			std::function<void(Args...)> function;
		};

		Array<ListenerData> listeners;
		ListenerID nextID;
		bool isDispatching;
		bool needsCleanup;
	};

	template <typename ... Args>
	auto EventDispatcher<Args...>::Subscribe(std::function<void(const Args&...)> function) -> Subscription
	{
		if (!function)
			return { };

		if (!state)
			state = std::make_shared<InternalState>();

		ListenerID id = state->nextID++;
		state->listeners.AddBack(id, std::move(function));

		return Subscription(state, id);
	}
	template <typename ... Args>
	template <typename Class>
	auto EventDispatcher<Args...>::Subscribe(Class* object, MemberFunction<void, Class, const Args&...> function) -> Subscription
	{
		if (object == nullptr || function == nullptr)
			return { };

		return Subscribe([object, function](const Args& ... args)
			{
				(object->*function)(args...);
			});
	}
	template <typename ... Args>
	void EventDispatcher<Args...>::Call(const Args&... arguments) const noexcept
	{
		if (!state)
			return;

		state->isDispatching = true;

		for (const auto& [id, function] : state->listeners)
			if (id != INVALID_ID)
			{
				try
				{
					function(arguments...);
				}
				catch (const std::exception& exception)
				{
					const char* message = exception.what();
					const char* end = message;
					while (*end != '\0') ++end;

					BLAZE_LOG_ERROR("Exception thrown inside EventDispatcher::Call: ", StringView(message, end));
				}
				catch (...)
				{
					BLAZE_LOG_ERROR("Unknown exception thrown inside EventDispatcher::Call");
				}
			}

		state->isDispatching = false;

		if (state->needsCleanup)
		{
			using ListenerData = typename InternalState::ListenerData;
			state->listeners.EraseIf([](const ListenerData& data) { return data.id == INVALID_ID; });

			state->needsCleanup = false;
		}
	}

	template <typename ... Args>
	EventDispatcher<Args...>::Subscription::Subscription(Subscription&& other) noexcept
		: state(std::move(other.state)), id(std::exchange(other.id, INVALID_ID))
	{
	}

	template <typename ... Args>
	EventDispatcher<Args...>::Subscription::~Subscription()
	{
		Unsubscribe();
	}

	template <typename ... Args>
	void EventDispatcher<Args...>::Subscription::Unsubscribe()
	{
		if (id == INVALID_ID)
			return;

		if (std::shared_ptr<InternalState> st = state.lock())
		{
			using ListenerData = typename InternalState::ListenerData;

			if (auto it = st->listeners.FindIterator(&ListenerData::id, id))
			{
				it->id = INVALID_ID;
				st->needsCleanup = true;
			}
			else
			{
				BLAZE_LOG_ERROR("Couldn't find listener in event dispatcher when unsubscribing from it");
			}
		}

		id = INVALID_ID;
	}

	template <typename ... Args>
	auto EventDispatcher<Args...>::Subscription::operator=(Subscription&& other) noexcept -> Subscription&
	{
		Unsubscribe();
		id = std::exchange(other.id, INVALID_ID);
		state = std::move(other.state);
		return *this;
	}

	template <typename ... Args>
	EventDispatcher<Args...>::Subscription::Subscription(std::weak_ptr<InternalState> state, ListenerID id)
		: state(state), id(id)
	{
		
	}
}