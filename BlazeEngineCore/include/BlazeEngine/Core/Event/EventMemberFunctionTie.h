#pragma once
#include "BlazeEngine/Core/Event/EventDispatcher.h"
#include "BlazeEngine/Core/Type/FunctionTraits.h"

namespace Blaze
{
	template<auto MemberFunction>
	class BLAZE_API EventMemberFunctionTie
	{
	public:
		using Arguments = MemberFunctionPointerTypeArgumentTypes<decltype(MemberFunction)>;
		using EventDispatcher = typename Arguments::template Apply<Blaze::EventDispatcher>;
		using ClassType = MemberFunctionPointerTypeClassType<decltype(MemberFunction)>;

		EventMemberFunctionTie() = default;
		EventMemberFunctionTie(EventDispatcher& dispatcher, ClassType& object) : subscription(dispatcher.Subscribe(&object, MemberFunction)) { }
		EventMemberFunctionTie(const EventMemberFunctionTie&) = delete;
		EventMemberFunctionTie(EventMemberFunctionTie&&) = default;
		~EventMemberFunctionTie() = default;

		EventMemberFunctionTie& operator=(const EventMemberFunctionTie&) = delete;
		EventMemberFunctionTie& operator=(EventMemberFunctionTie&&) = default;
	private:
		typename EventDispatcher::Subscription subscription;
	};
}
