#pragma once
#include "BlazeEngine/Core/Debug/Logger.h"

namespace Blaze
{			
	template<typename T, AllocatorType Allocator = DefaultAllocator>
	class Handle
	{
	public:
		using ValueType = T;
		using AllocatorType = Allocator;
		
		Handle(Allocator&& allocator = { });
		Handle(Handle&& other) noexcept;
		template<typename S> requires IsDerivedFrom<S, T> && std::is_polymorphic_v<T>
		Handle(Handle<S, Allocator>&& other) noexcept;
		~Handle();
	
		bool Empty() const;
		void Clear();

		T* Ptr();
		const T* Ptr() const;

		operator T* ();
		operator const T* () const;
		
		T* operator->() const;
		T& operator*() const;
	
		bool operator==(const Handle& other) const;		
		bool operator!=(const Handle& other) const;
	
		Handle& operator=(Handle&& other) noexcept; 
		template<typename S> requires IsDerivedFrom<S, T>&& std::is_polymorphic_v<T>
		Handle& operator=(Handle<S, Allocator>&& other) noexcept;
	
		template<typename ... Args> requires IsConstructibleFrom<T, Args...>
		static Handle Create(Args&& ... args);
	private:
		T* ptr;
		BLAZE_ALLOCATOR_ATTRIBUTE Allocator allocator;

		template<typename U, ::Blaze::AllocatorType OtherAllocator>
		friend class ::Blaze::Handle;
	};			
}

#include "BlazeEngine/Core/Common/HandleImpl.h"