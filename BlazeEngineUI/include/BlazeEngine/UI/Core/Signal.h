#pragma once
#include <BlazeEngine/Core/BlazeEngineCoreDefines.h>
#include <BlazeEngine/Core/Type/FunctionTraits.h>

namespace Blaze::UI
{
	template<typename ... Args>
	class Signaler
	{
	public:
		class Subscription;

		Signaler();
		Signaler(const Signaler&) = delete;
		Signaler(Signaler&& other) noexcept;
		~Signaler();

		template<auto MemberFunction> requires SameAs<MemberFunctionPointerTypeArgumentTypes<decltype(MemberFunction)>, TypeGroup<const Args&...>>
		Subscription Subscribe(MemberFunctionPointerTypeClassType<decltype(MemberFunction)>* object);

		bool Call(const Args& ... args) const;

		bool operator() (const Args& ... args) const;

		bool IsProcessingCall() const;

		template<typename Callable> requires std::invocable<Callable, Args...> && OneOf<std::invoke_result_t<Callable, Args...>, bool, void>
		Signaler& operator+=(Callable&& callable);

		Signaler& operator=(const Signaler&) = delete;
		Signaler& operator=(Signaler&& other) noexcept;
	private:
		class LocalSubscriptionBase;
		template<typename>
		class LocalSubscription;

		Subscription* head;
		mutable bool processingCall;

		void Clear();
		void GetNewSubscriptionLocation(Subscription**& prevPtr, Subscription*& next);
	};

#define SIGNAL_SUBSCRIPTION(className, functionName, signaler) decltype(signaler)::Subscription functionName##Subscription = signaler.Subscribe<&className::functionName>(this);

	template<typename T>
	class Signal
	{
	public:
		using Signaler = Signaler<T>;
		using Subscription = Signaler::Subscription;
	};

	template<typename ... Args>
	class Signaler<Args...>::Subscription
	{
	public:
		Subscription();
		Subscription(const Subscription&) = delete;
		Subscription(Subscription&& other) noexcept;
		virtual ~Subscription();

		void Unsubscribe();

		Subscription& operator=(const Subscription&) = delete;
		Subscription& operator=(Subscription&& other) noexcept;
	private:
		using SignalFunction = Function<bool, void*, const Args&...>;

		Subscription** prevPtr;
		Subscription* next;
		SignalFunction signalFunction;
		void* object;

		void Unlink();

		Subscription(Subscription** prevPtr, Subscription* next, SignalFunction function, void* object);

		friend class Signaler;
	};
}

#include <BlazeEngine/UI/Core/SignalImpl.h>