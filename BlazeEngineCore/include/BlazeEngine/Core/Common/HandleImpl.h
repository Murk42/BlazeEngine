#include "Handle.h"
#pragma once

namespace Blaze
{
	template<typename T, AllocatorType Allocator>
	inline Handle<T, Allocator>::Handle(Allocator&& allocator)
		: ptr(nullptr), allocator(std::move(allocator))
	{
	}
	template<typename T, AllocatorType Allocator>
	inline Handle<T, Allocator>::Handle(Handle&& other) noexcept
		: ptr(std::exchange(other.ptr, nullptr)), allocator(std::move(other.allocator))
	{
	}
	template<typename T, AllocatorType Allocator>
	template<typename S> requires IsDerivedFrom<S, T>&& std::is_polymorphic_v<T>
	inline Handle<T, Allocator>::Handle(Handle<S, Allocator>&& other) noexcept
		: ptr(static_cast<T*>(std::exchange(other.ptr, nullptr))), allocator(std::move(other.allocator))
	{
	}
	template<typename T, AllocatorType Allocator>
	inline Handle<T, Allocator>::~Handle()
	{
		Clear();
	}
	template<typename T, AllocatorType Allocator>
	inline bool Handle<T, Allocator>::Empty() const
	{
		return ptr == nullptr;
	}
	template<typename T, AllocatorType Allocator>
	inline void Handle<T, Allocator>::Clear()
	{
		if (ptr)
		{
			if constexpr (std::is_polymorphic_v<T>)
			{
				void* objectMemoryStart = dynamic_cast<void*>(ptr);
				ptr->~T();
				allocator.Free(objectMemoryStart);
				ptr = nullptr;
			}
			else
			{
				ptr->~T();
				allocator.Free(ptr);
				ptr = nullptr;
			}
		}
	}
	template<typename T, AllocatorType Allocator>
	inline T* Handle<T, Allocator>::Ptr()
	{
		return ptr;
	}
	template<typename T, AllocatorType Allocator>
	inline const T* Handle<T, Allocator>::Ptr() const
	{
		return ptr;
	}
	template<typename T, AllocatorType Allocator>
	inline Handle<T, Allocator>::operator T* ()
	{
		return ptr;
	}
	template<typename T, AllocatorType Allocator>
	inline Handle<T, Allocator>::operator const T* () const
	{
		return ptr;
	}
	template<typename T, AllocatorType Allocator>
	inline T* Handle<T, Allocator>::operator->() const
	{
		if (ptr == nullptr)
			BLAZE_LOG_FATAL("Trying to access empty handle");

		return ptr;
	}
	template<typename T, AllocatorType Allocator>
	inline T& Handle<T, Allocator>::operator*() const
	{
		if (ptr == nullptr)
			BLAZE_LOG_FATAL("Trying to access empty handle");

		return *ptr;
	}
	template<typename T, AllocatorType Allocator>
	inline bool Handle<T, Allocator>::operator==(const Handle& other) const
	{
		return ptr == other.ptr;
	}
	template<typename T, AllocatorType Allocator>
	inline bool Handle<T, Allocator>::operator!=(const Handle& other) const
	{
		return ptr != other.ptr;
	}
	template<typename T, AllocatorType Allocator>
	inline auto Handle<T, Allocator>::operator=(Handle&& other) noexcept -> Handle&
	{
		Clear();

		ptr = std::exchange(other.ptr, nullptr);
		allocator = std::move(other.allocator);

		return *this;
	}
	template<typename T, AllocatorType Allocator>
	template<typename S> requires IsDerivedFrom<S, T>&& std::is_polymorphic_v<T>
	inline auto Handle<T, Allocator>::operator=(Handle<S, Allocator>&& other) noexcept -> Handle&
	{
		Clear();

		ptr = static_cast<T*>(std::exchange(other.ptr, nullptr));
		allocator = std::move(other.allocator);

		return *this;
	}

	template<typename T, AllocatorType Allocator>
	template<typename ... Args> requires IsConstructibleFrom<T, Args...>
	inline auto Handle<T, Allocator>::Create(Args && ...args) -> Handle
	{
		Handle<T, Allocator> handle;

		T* object = static_cast<T*>(handle.allocator.Allocate(sizeof(T)));
		std::construct_at(object, std::forward<Args>(args)...);

		handle.ptr = static_cast<T*>(object);

		return handle;
	}
}