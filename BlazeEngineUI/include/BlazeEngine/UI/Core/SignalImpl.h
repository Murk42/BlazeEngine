#pragma once
#include "SignalImpl.h"
#include "BlazeEngine/UI/Core/Signal.h"

namespace Blaze::UI
{
	template <typename ... Args>
	class Signaler<Args...>::LocalSubscriptionBase : public Subscription
	{
	public:
		LocalSubscriptionBase(Subscription** prevPtr, Subscription* next, Subscription::SignalFunction function, void* object)
			: Subscription(prevPtr, next, function, object)
		{
		}
		~LocalSubscriptionBase() override = default;
	};

	template <typename ... Args>
	template <typename Callable>
	class Signaler<Args...>::LocalSubscription : public LocalSubscriptionBase
	{
	public:
		LocalSubscription(Subscription** prevPtr, Subscription* next, Callable&& callable)
			: LocalSubscriptionBase(prevPtr, next, &LocalSubscription::Call, this), callable(std::move(callable))
		{
		}
		~LocalSubscription() override = default;
	private:
		Callable callable;

		static bool Call(void* argument, const Args& ... args)
		{
			if constexpr (SameAs<std::invoke_result_t<Callable, Args...>, bool>)
			{
				return static_cast<LocalSubscription*>(argument)->callable(args...);
			}
			else
			{
				static_cast<LocalSubscription*>(argument)->callable(args...);
				return true;
			}
		}
	};

	template <typename ... Args>
	Signaler<Args...>::Signaler()
		: head(nullptr), processingCall(false)
	{
	}

	template <typename ... Args>
	Signaler<Args...>::Signaler(Signaler&& other) noexcept
		: head(std::exchange(other.head, nullptr)), processingCall(false)
	{
		if (head != nullptr && head->prevPtr != nullptr)
			head->prevPtr = &head;

		if (other.processingCall)
			BLAZE_LOG_ERROR("Signaler moved while processing call");
	}

	template <typename ... Args>
	Signaler<Args...>::~Signaler()
	{
		if (processingCall)
			BLAZE_LOG_ERROR("Signaler destroyed while processing call");

		Clear();
	}

	template <typename ... Args>
	void Signaler<Args...>::Clear()
	{
		Subscription* it = head;

		while (it != nullptr)
		{
			Subscription* next = it->next;
			LocalSubscriptionBase* localSubscription = dynamic_cast<LocalSubscriptionBase*>(it);

			it->Unsubscribe();

			if (localSubscription != nullptr)
				delete localSubscription;

			it = next;
		}

		head = nullptr;
	}

	template<typename ...Args>
	inline void Signaler<Args...>::GetNewSubscriptionLocation(Subscription**& prevPtr, Subscription*& next)
	{
		prevPtr = &head;
		next = head;
		while (next != nullptr)
		{
			prevPtr = &next->next;
			next = next->next;
		}
	}

	template<typename ...Args>
	template<auto MemberFunction> requires SameAs<MemberFunctionPointerTypeArgumentTypes<decltype(MemberFunction)>, TypeGroup<const Args&...>>
	auto Signaler<Args...>::Subscribe(MemberFunctionPointerTypeClassType<decltype(MemberFunction)>* object) -> Subscription
	{
		using ReturnType = MemberFunctionPointerTypeReturnType<decltype(MemberFunction)>;

		if (object == nullptr)
			return { };

		auto func = [](void* obj, const Args& ... args) -> bool
			{
				if constexpr (SameAs< ReturnType, void>)
				{
					(reinterpret_cast<decltype(object)>(obj)->*MemberFunction)(args...);
					return true;
				}
				else
				{
					static_assert(SameAs<ReturnType, bool>, "Signal function return type must be either void or bool");

					return (reinterpret_cast<decltype(object)>(obj)->*MemberFunction)(args...);
				}
			};

		Subscription** prevPtr, * next;
		GetNewSubscriptionLocation(prevPtr, next);

		Subscription subscription{ prevPtr, next, func, object };

		return subscription;
	}

	template<typename ...Args>
	template<typename Callable> requires std::invocable<Callable, Args...>&& OneOf<std::invoke_result_t<Callable, Args...>, bool, void>
	inline auto Signaler<Args...>::operator+=(Callable&& callable) -> Signaler&
	{
		Subscription** prevPtr, * next;
		GetNewSubscriptionLocation(prevPtr, next);

		auto subscription = new LocalSubscription<RemoveCVRef<Callable>>(prevPtr, next, std::move(callable));

		return *this;
	}

	template <typename ... Args>
	bool Signaler<Args...>::Call(const Args&... args) const
	{
		if (processingCall)
			return false;

		processingCall = true;
		struct ProcessingGuard
		{
			bool& processingCall;

			~ProcessingGuard()
			{
				processingCall = false;
			}
		} processingGuard{ processingCall };

		Subscription* it = head;

		bool blocked = false;
		while (it != nullptr)
		{
			Subscription* next = it->next;

			if (it->signalFunction == nullptr)
			{
				BLAZE_LOG_ERROR("Signal subscription has nullptr signal function");
				it = next;
				continue;
			}

			if (!it->signalFunction(it->object, args...))
			{
				blocked = true;
				break;
			}

			it = next;
		}

		return !blocked;
	}

	template <typename ... Args>
	bool Signaler<Args...>::operator()(const Args&... args) const
	{
		return Call(args...);
	}

	template <typename ... Args>
	bool Signaler<Args...>::IsProcessingCall() const
	{
		return processingCall;
	}

	template <typename ... Args>
	Signaler<Args...>& Signaler<Args...>::operator=(Signaler&& other) noexcept
	{
		if (this == &other)
			return *this;

		if (processingCall)
			BLAZE_LOG_ERROR("Signaler assigned while processing call");

		Clear();
		head = std::exchange(other.head, nullptr);

		if (head != nullptr && head->prevPtr != nullptr)
			head->prevPtr = &head;

		processingCall = false;

		return *this;
	}

	template <typename ... Args>
	Signaler<Args...>::Subscription::Subscription()
		: prevPtr(nullptr), next(nullptr), signalFunction(nullptr), object(nullptr)
	{
	}

	template <typename ... Args>
	Signaler<Args...>::Subscription::Subscription(Subscription&& other) noexcept : 
		prevPtr(std::exchange(other.prevPtr, nullptr)), 
		next(std::exchange(other.next, nullptr)), 
		signalFunction(std::exchange(other.signalFunction, nullptr)), 
		object(std::exchange(other.object, nullptr))
	{
		if (prevPtr != nullptr)
			*prevPtr = this;

		if (next != nullptr)
			next->prevPtr = &next;
	}

	template <typename ... Args>
	Signaler<Args...>::Subscription::~Subscription()
	{
		Unlink();
	}

	template <typename ... Args>
	void Signaler<Args...>::Subscription::Unsubscribe()
	{
		Unlink();
	}

	template <typename ... Args>
	auto Signaler<Args...>::Subscription::operator=(Subscription&& other) noexcept -> Subscription&
	{
		if (this == &other)
			return *this;

		Unlink();

		prevPtr = std::exchange(other.prevPtr, nullptr);
		next = std::exchange(other.next, nullptr);
		signalFunction = std::exchange(other.signalFunction, nullptr);
		object = std::exchange(other.object, nullptr);

		if (prevPtr != nullptr)
			*prevPtr = this;

		if (next != nullptr)
			next->prevPtr = &next;

		return *this;
	}

	template <typename ... Args>
	inline void Signaler<Args...>::Subscription::Unlink()
	{
		if (signalFunction == nullptr)
			return;

		if (prevPtr != nullptr)
			*prevPtr = next;

		if (next != nullptr)
			next->prevPtr = prevPtr;

		prevPtr = nullptr;
		next = nullptr;
		signalFunction = nullptr;
		object = nullptr;
	}

	template <typename ... Args>
	Signaler<Args...>::Subscription::Subscription(Subscription** prevPtr, Subscription* next, SignalFunction function, void* object)
		: prevPtr(prevPtr), next(next), signalFunction(function), object(object)
	{
		if (prevPtr == nullptr)
		{
			this->signalFunction = nullptr;
			this->object = nullptr;
			return;
		}

		if (next != nullptr)
			next->prevPtr = &this->next;

		*prevPtr = this;
	}
}