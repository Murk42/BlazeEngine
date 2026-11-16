#pragma once
#include "BlazeEngine/Core/Container/ArrayIterator.h"
#include "BlazeEngine/Core/Debug/Logger.h"
#include <memory>
#include "Array.h"

namespace Blaze
{
	template<typename T, AllocatorType Allocator>
	inline Array<T, Allocator>::Array()
		: ptr(nullptr), count(0), reserved(0)
	{
	}
	template<typename T, AllocatorType Allocator>
	inline Array<T, Allocator>::Array(const Array& other) requires std::copy_constructible<typename Array<T, Allocator>::StoredType>
		: ptr(nullptr), count(0), reserved(0)
	{
		CopyConstructUnsafe(other.ptr, other.count);
	}
	template<typename T, AllocatorType Allocator>
	inline Array<T, Allocator>::Array(Array&& other) noexcept
		: ptr(other.ptr), count(other.count), reserved(other.reserved)
	{
		other.ptr = nullptr;
		other.count = 0;
		other.reserved = 0;
	}
	template<typename T, AllocatorType Allocator>
	inline Array<T, Allocator>::Array(const ArrayView<T>& other) requires std::copy_constructible<typename Array<T, Allocator>::StoredType>
		: ptr(nullptr), count(0), reserved(0)
	{
		CopyConstructUnsafe(other.Ptr(), other.Count());
	}
	template<typename T, AllocatorType Allocator>
	inline Array<T, Allocator>::Array(const StoredType* begin, const StoredType* end) requires std::copy_constructible<typename Array<T, Allocator>::StoredType>
		: ptr(nullptr), count(0), reserved(0)
	{
		if (begin == nullptr || end == nullptr)
			return;

		CopyConstructUnsafe(begin, end - begin);
	}
	template<typename T, AllocatorType Allocator>
	inline Array<T, Allocator>::Array(Iterator begin, Iterator end) requires std::copy_constructible<typename Array<T, Allocator>::StoredType>
		: ptr(nullptr), count(0), reserved(0)
	{
		if (begin.IsNull() || end.IsNull())
			return;

		CopyConstructUnsafe(begin.Ptr(), end.Ptr() - begin.Ptr());
	}
	template<typename T, AllocatorType Allocator>
	template<typename F> requires std::invocable<F, typename Array<T, Allocator>::StoredType*, uintMem>
	inline Array<T, Allocator>::Array(uintMem count, const F& constructFunction)
		: Array()
	{
		ResizeWithFunction(count, constructFunction);
	}
	template<typename T, AllocatorType Allocator>
	template<typename ... Args> requires IsConstructibleFrom<typename Array<T, Allocator>::StoredType, Args...>
	inline Array<T, Allocator>::Array(uintMem count, Args&& ... args)
		: Array()
	{
		ptr = (StoredType*)allocator.Allocate(count * sizeof(StoredType));
		this->count = count;
		this->reserved = count;

		//Not forwarded, every element is constructed from the same arguments
		for (uintMem i = 0; i < count; ++i)
			std::construct_at(ptr + i, args...);
	}
	template<typename T, AllocatorType Allocator>
	template<typename T2, uintMem S> requires IsConvertibleTo<const T2&, typename Array<T, Allocator>::StoredType>
	inline Array<T, Allocator>::Array(const T2(&other)[S])
		: ptr(nullptr), count(0), reserved(0)
	{
		CopyConstructUnsafe(other, S);
	}
	template<typename T, AllocatorType Allocator>
	template<typename T2> requires IsConvertibleTo<const T2&, typename Array<T, Allocator>::StoredType>
	inline Array<T, Allocator>::Array(const std::initializer_list<T2>& other)
		: ptr(nullptr), count(0), reserved(0)
	{
		CopyConstructUnsafe(other.begin(), other.size());
	}
	template<typename T, AllocatorType Allocator>
	template<typename T2> requires IsConvertibleTo<const T2&, typename Array<T, Allocator>::StoredType>
	inline Array<T, Allocator>::Array(const T2* ptr, uintMem count)
		: ptr(nullptr), count(0), reserved(0)
	{
		if (count == 0)
			return;

		if (ptr != nullptr)
			CopyConstructUnsafe(ptr, count);
		else
		{
			this->ptr = ReallocateUnsafe(count);

			for (uintMem i = 0; i < count; ++i)
				std::construct_at(this->ptr + i);

			this->count = count;
		}
	}
	template<typename T, AllocatorType Allocator>
	template<typename T2, AllocatorType Allocator2> requires IsConvertibleTo<const T2&, typename Array<T, Allocator>::StoredType>
	inline Array<T, Allocator>::Array(const Array<T2, Allocator2>& other)
		: ptr(nullptr), count(0), reserved(0)
	{
		CopyConstructUnsafe(other.ptr, other.count);
	}
	template<typename T, AllocatorType Allocator>
	template<typename T2> requires IsConvertibleTo<const T2&, typename Array<T, Allocator>::StoredType>
	inline Array<T, Allocator>::Array(const ArrayView<T2>& other)
		: ptr(nullptr), count(0), reserved(0)
	{
		CopyConstructUnsafe(other.Ptr(), other.Count());
	}
	template<typename T, AllocatorType Allocator>
	inline Array<T, Allocator>::~Array()
	{
		Clear();
	}
	template<typename T, AllocatorType Allocator>
	inline void Array<T, Allocator>::Clear()
	{
		std::destroy_n(ptr, count);
		allocator.Free(ptr);
		ptr = nullptr;
		count = 0;
		reserved = 0;
	}
	template<typename T, AllocatorType Allocator>
	inline bool Array<T, Allocator>::Empty() const
	{
		return count == 0;
	}
	template<typename T, AllocatorType Allocator>
	inline uintMem Array<T, Allocator>::Count() const
	{
		return count;
	}
	template<typename T, AllocatorType Allocator>
	inline uintMem Array<T, Allocator>::ReservedCount() const
	{
		return reserved;
	}
	template<typename T, AllocatorType Allocator>
	template<typename ...Args> requires IsConstructibleFrom<T, Args...>
	inline auto Array<T, Allocator>::AddBack(Args&& ...args) -> Iterator requires std::move_constructible<StoredType>
	{
		if (auto newPtr = ReallocateUnsafe(count + 1))
		{
			//Firstly construct the new element. This solves the edge case where 'args' is one of the elements
			//in the array and is going to be moved or copied as the new element, so we need to do that first, 
			//before we move the old elements.
			std::construct_at(newPtr + count, std::forward<Args>(args)...);

			for (uintMem i = 0; i < count; ++i)
				std::construct_at(newPtr + i, std::move(ptr[i]));

			std::destroy_n(ptr, count);
			allocator.Free(ptr);
			ptr = newPtr;
		}
		else
		{
			std::construct_at(ptr + count, std::forward<Args>(args)...);
		}

		++count;

		return LastIterator();
	}
	template<typename T, AllocatorType Allocator>
	template<typename ...Args> requires IsConstructibleFrom<T, Args...>
	inline auto Array<T, Allocator>::TryAddBack(Args && ...args) -> Iterator
	{
		if (count < reserved)
		{
			std::construct_at(ptr + count, std::forward<Args>(args)...);
			++count;

			return Iterator(ptr + count - 1);
		}
		else
			return Iterator();

	}
	template<typename T, AllocatorType Allocator>
	template<typename ...Args> requires IsConstructibleFrom<T, Args...>
	inline auto Array<T, Allocator>::AddAt(uintMem index, Args && ...args) -> Iterator requires std::move_constructible<StoredType> && std::is_move_assignable_v<StoredType>
	{
#ifdef BLAZE_INVALID_ITERATOR_CHECK
		if (index > count)
			BLAZE_LOG_FATAL("Trying to add an element outside the array");
#endif
		if (index == count)
			return AddBack(std::forward<Args>(args)...);

		if (auto newPtr = ReallocateUnsafe(count + 1); newPtr)
		{
			//Firstly construct the new element (explained in the AddBack method)
			std::construct_at(newPtr + index, std::forward<Args>(args)...);

			for (uintMem i = 0; i < index; ++i)
				std::construct_at(newPtr + i, std::move(ptr[i]));

			for (uintMem i = index; i < count; ++i)
				std::construct_at(newPtr + i + 1, std::move(ptr[i]));

			std::destroy_n(ptr, count);
			allocator.Free(ptr);
			ptr = newPtr;
		}
		else
		{
			//Constructed before shifting, because 'args' might reference an element that is about to be moved
			StoredType temp(std::forward<Args>(args)...);

			std::construct_at(ptr + count, std::move(ptr[count - 1]));

			for (uintMem i = count - 1; i > index; --i)
				ptr[i] = std::move(ptr[i - 1]);

			ptr[index] = std::move(temp);
		}
		++count;

		return Iterator(ptr + index);
	}
	template<typename T, AllocatorType Allocator>
	template<typename ...Args> requires IsConstructibleFrom<T, Args...>
	inline auto Array<T, Allocator>::AddAt(Iterator it, Args && ...args) -> Iterator requires std::move_constructible<StoredType>&& std::is_move_assignable_v<StoredType>
	{
		return AddAt(it.Ptr() - ptr, std::forward<Args>(args)...);
	}
	template<typename T, AllocatorType Allocator>
	inline void Array<T, Allocator>::Append(const ArrayView<T>& other) requires std::copy_constructible<StoredType>
	{
		if (auto newPtr = ReallocateUnsafe(count + other.Count()))
		{
			//Firstly construct the new elements (explained in the AddBack method)
			for (uintMem i = 0; i < other.Count(); ++i)
				std::construct_at(newPtr + count + i, other[i]);

			for (uintMem i = 0; i < count; ++i)
				std::construct_at(newPtr + i, std::move(ptr[i]));

			std::destroy_n(ptr, count);
			allocator.Free(ptr);
			ptr = newPtr;
		}
		else
		{
			for (uintMem i = 0; i < other.Count(); ++i)
				std::construct_at(ptr + count + i, other[i]);
		}

		count += other.Count();
	}
	template<typename T, AllocatorType Allocator>
	inline void Array<T, Allocator>::Append(Array&& other) requires std::move_constructible<StoredType>
	{
		if (auto newPtr = ReallocateUnsafe(count + other.count))
		{
			//Firstly construct the new elements (explained in the AddBack method)
			for (uintMem i = 0; i < other.count; ++i)
				std::construct_at(newPtr + i + count, std::move(other.ptr[i]));

			for (uintMem i = 0; i < count; ++i)
				std::construct_at(newPtr + i, std::move(ptr[i]));

			std::destroy_n(ptr, count);
			allocator.Free(ptr);
			ptr = newPtr;
		}
		else
		{
			for (uintMem i = 0; i < other.count; ++i)
				std::construct_at(ptr + i + count, std::move(other.ptr[i]));
		}

		count += other.count;

		other.Clear();
	}
	template<typename T, AllocatorType Allocator>
	inline void Array<T, Allocator>::Insert(uintMem index, ArrayView<T> array) requires std::copy_constructible<StoredType> && std::is_copy_assignable_v<StoredType>
	{
#ifdef BLAZE_INVALID_ITERATOR_CHECK
		if (index > count)
			BLAZE_LOG_FATAL("Trying to add an element outside the array");
#endif

		if (index == count)
		{
			Append(array);
			return;
		}

		const uintMem insertCount = array.Count();

		if (auto newPtr = ReallocateUnsafe(count + insertCount))
		{
			//Firstly construct the new elements (explained in the AddBack method)
			for (uintMem i = 0; i < insertCount; ++i)
				std::construct_at(newPtr + index + i, array[i]);

			for (uintMem i = 0; i < index; ++i)
				std::construct_at(newPtr + i, std::move(ptr[i]));

			for (uintMem i = index; i < count; ++i)
				std::construct_at(newPtr + i + insertCount, std::move(ptr[i]));

			std::destroy_n(ptr, count);
			allocator.Free(ptr);
			ptr = newPtr;
		}
		else
		{
			//If the source is a part of this array it is copied first, shifting the elements would change it
			Array sourceCopy;
			const StoredType* source = array.Ptr();
			if (source >= ptr && source < ptr + count)
			{
				sourceCopy.Append(array);
				source = sourceCopy.ptr;
			}

			//Shift the elements from 'index' onward by 'insertCount', starting from the last one so none is overwritten
			//before it is moved. Slots past the old end aren't constructed yet
			for (uintMem i = count; i > index; --i)
			{
				const uintMem dst = i - 1 + insertCount;

				if (dst >= count)
					std::construct_at(ptr + dst, std::move(ptr[i - 1]));
				else
					ptr[dst] = std::move(ptr[i - 1]);
			}

			for (uintMem i = 0; i < insertCount; ++i)
				if (index + i >= count)
					std::construct_at(ptr + index + i, source[i]);
				else
					ptr[index + i] = source[i];
		}

		count += insertCount;
	}
	template<typename T, AllocatorType Allocator>
	inline void Array<T, Allocator>::Insert(Iterator it, ArrayView<T> array) requires std::copy_constructible<StoredType> && std::is_copy_assignable_v<StoredType>
	{
		Insert(it.Ptr() - ptr, array);
	}
	template<typename T, AllocatorType Allocator>
	inline Array<T, Allocator> Array<T, Allocator>::Split(Iterator it)
	{
		return Split(it.Ptr() - ptr);
	}
	template<typename T, AllocatorType Allocator>
	inline Array<T, Allocator> Array<T, Allocator>::Split(uintMem index)
	{
#ifdef BLAZE_INVALID_ITERATOR_CHECK
		if (index > count)
		{
			BLAZE_LOG_FATAL("Trying to add an element outside the array");
			return { };
		}
#endif

		Array<T, Allocator> result(count - index, [this, index](StoredType* dst, uintMem i) {
			std::construct_at(dst, std::move(ptr[index + i]));
			});

		//Destroys the moved-from elements and shrinks the buffer if needed
		Splice(index, count - index);

		return result;
	}
	template<typename T, AllocatorType Allocator>
	inline void Array<T, Allocator>::EraseLast() requires std::is_move_constructible_v<StoredType>
	{
		if (count == 0)
		{
			BLAZE_LOG_FATAL("Trying to erase the last element of an empty array.");
			return;
		}

		if (auto newPtr = ReallocateUnsafe(count - 1))
		{
			for (uintMem i = 0; i < count - 1; ++i)
				std::construct_at(newPtr + i, std::move(ptr[i]));

			std::destroy_n(ptr, count);
			allocator.Free(ptr);
			ptr = newPtr;
		}
		else
		{
			std::destroy_at(ptr + count - 1);
		}

		count--;
	}
	template<typename T, AllocatorType Allocator>
	inline void Array<T, Allocator>::EraseAt(uintMem index) requires std::is_move_assignable_v<StoredType> || std::is_move_constructible_v<StoredType>
	{
#ifdef BLAZE_INVALID_ITERATOR_CHECK
		if (index >= count)
			BLAZE_LOG_FATAL("Trying to erase an element outside the array");
#endif

		if (auto newPtr = ReallocateUnsafe(count - 1))
		{
			for (uintMem i = 0; i < index; ++i)
				std::construct_at(newPtr + i, std::move(ptr[i]));

			for (uintMem i = index; i < count - 1; ++i)
				std::construct_at(newPtr + i, std::move(ptr[i + 1]));

			std::destroy_n(ptr, count);
			allocator.Free(ptr);
			ptr = newPtr;
		}
		else
		{
			if constexpr (std::is_move_assignable_v<StoredType>)
				for (uintMem i = index; i < count - 1; ++i)
					ptr[i] = std::move(ptr[i + 1]);
			else
				for (uintMem i = index; i < count - 1; ++i)
				{
					std::destroy_at(ptr + i);
					std::construct_at(ptr + i, std::move(ptr[i + 1]));
				}

			std::destroy_at(ptr + count - 1);
		}

		count--;
	}
	template<typename T, AllocatorType Allocator>
	inline void Array<T, Allocator>::EraseAt(Iterator it) requires std::is_move_assignable_v<StoredType> || std::is_move_constructible_v<StoredType>
	{
		EraseAt(it.Ptr() - ptr);
	}
	template<typename T, AllocatorType Allocator>
	inline bool Array<T, Allocator>::Erase(const T& value) requires std::equality_comparable<StoredType>
	{
		if (auto it = FindIterator(value); !it.IsNull())
		{
			EraseAt(it);
			return true;
		}

		return false;
	}
	template<typename T, AllocatorType Allocator>
	inline void Array<T, Allocator>::Splice(uintMem index, uintMem eraseCount) requires std::is_move_assignable_v<StoredType> || std::is_move_constructible_v<StoredType>
	{
#ifdef BLAZE_INVALID_ITERATOR_CHECK
		if (index > count || eraseCount > count - index)
			BLAZE_LOG_FATAL("Trying to erase an element outside the array");
#endif

		if (eraseCount == 0)
			return;

		if (eraseCount == count)
		{
			Clear();
			return;
		}

		if (auto newPtr = ReallocateUnsafe(count - eraseCount))
		{
			for (uintMem i = 0; i < index; ++i)
				std::construct_at(newPtr + i, std::move(ptr[i]));

			for (uintMem i = index; i < count - eraseCount; ++i)
				std::construct_at(newPtr + i, std::move(ptr[i + eraseCount]));

			std::destroy_n(ptr, count);
			allocator.Free(ptr);
			ptr = newPtr;
		}
		else
		{
			if constexpr (std::is_move_assignable_v<StoredType>)
			{
				for (uintMem i = index; i < count - eraseCount; ++i)
					ptr[i] = std::move(ptr[i + eraseCount]);
			}
			else
			{
				for (uintMem i = index; i < count - eraseCount; ++i)
				{
					std::destroy_at(ptr + i);
					std::construct_at(ptr + i, std::move(ptr[i + eraseCount]));
				}
			}

			std::destroy_n(ptr + count - eraseCount, eraseCount);
		}

		count -= eraseCount;
	}
	template<typename T, AllocatorType Allocator>
	template<typename Callable> requires std::invocable<Callable, const T&>&& std::convertible_to<std::invoke_result_t<Callable, const T&>, bool>
	inline bool Array<T, Allocator>::EraseIf(const Callable& callable)
	{
		if (auto it = FindIterator<Callable>(callable); !it.IsNull())
		{
			EraseAt(it);
			return true;
		}

		return false;
	}
	template<typename T, AllocatorType Allocator>
	template<typename ...Args> requires IsConstructibleFrom<T, Args...>
	inline void Array<T, Allocator>::Resize(uintMem newCount, Args&& ...args) requires std::move_constructible<StoredType>
	{
		auto newPtr = ReallocateUnsafe(newCount);

		if (newCount < count)
		{
			if (newPtr != nullptr)
			{
				for (uintMem i = 0; i < newCount; ++i)
					std::construct_at(newPtr + i, std::move(ptr[i]));

				std::destroy_n(ptr, count);

				allocator.Free(ptr);
				ptr = newPtr;
			}
			else
				std::destroy_n(ptr + newCount, count - newCount);
		}
		else
		{
			if (newPtr != nullptr)
			{
				for (uintMem i = 0; i < count; ++i)
					std::construct_at(newPtr + i, std::move(ptr[i]));

				std::destroy_n(ptr, count);

				allocator.Free(ptr);
				ptr = newPtr;
			}

			//Not forwarded, every element is constructed from the same arguments
			for (uintMem i = count; i < newCount; ++i)
				std::construct_at(ptr + i, args...);
		}

		count = newCount;
	}
	template<typename T, AllocatorType Allocator>
	template<typename F> requires std::invocable<F, typename Array<T, Allocator>::template StoredType*, uintMem>
	inline void Array<T, Allocator>::ResizeWithFunction(uintMem newCount, const F& constructFunction) requires std::move_constructible<StoredType>
	{
		auto newPtr = ReallocateUnsafe(newCount);

		if (newCount < count)
		{
			if (newPtr != nullptr)
			{
				for (uintMem i = 0; i < newCount; ++i)
					std::construct_at(newPtr + i, std::move(ptr[i]));

				std::destroy_n(ptr, count);

				allocator.Free(ptr);
				ptr = newPtr;
			}
			else
				std::destroy_n(ptr + newCount, count - newCount);
		}
		else
		{
			if (newPtr != nullptr)
			{
				for (uintMem i = 0; i < count; ++i)
					std::construct_at(newPtr + i, std::move(ptr[i]));

				std::destroy_n(ptr, count);

				allocator.Free(ptr);
				ptr = newPtr;
			}

			for (uintMem i = count; i < newCount; ++i)
				constructFunction(ptr + i, i);
		}

		count = newCount;
	}
	template<typename T, AllocatorType Allocator>
	inline void Array<T, Allocator>::ReserveExactly(uintMem reservedCount)
	{
		if (auto newPtr = ReallocateUnsafe(reservedCount))
		{
			std::destroy_n(ptr, count);
			allocator.Free(ptr);

			ptr = newPtr;
			count = 0;
		}
		else
		{
			std::destroy_n(ptr, count);
			count = 0;
		}
	}
	template<typename T, AllocatorType Allocator>
	inline void Array<T, Allocator>::ReserveAdditional(uintMem reservedCount) requires IsConstructibleFrom<T, T&&>
	{
		if (auto newPtr = ReallocateUnsafe(count + reservedCount))
		{
			for (uintMem i = 0; i < count; ++i)
				std::construct_at(newPtr + i, std::move(ptr[i]));

			std::destroy_n(ptr, count);
			allocator.Free(ptr);

			ptr = newPtr;
		}
	}
	template<typename T, AllocatorType Allocator>
	inline uintMem Array<T, Allocator>::Find(const T& value) const requires std::equality_comparable<StoredType>
	{
		for (uintMem i = 0; i < count; ++i)
			if (ptr[i] == static_cast<const StoredType&>(value))
				return i;
		return count;
	}
	template<typename T, AllocatorType Allocator>
	template<typename M, typename C> requires std::equality_comparable<M>
	inline uintMem Array<T, Allocator>::Find(const M C::* memberToCompare, const M& value)
{
	for (uintMem i = 0; i < count; ++i)
		if (ptr[i].*memberToCompare == value)
			return i;
	return count;
}
	template<typename T, AllocatorType Allocator>
	template<typename Callable> requires std::invocable<Callable, const T&>&& std::convertible_to<std::invoke_result_t<Callable, const T&>, bool>
	inline uintMem Array<T, Allocator>::Find(const Callable& callable) const
	{
		for (uintMem i = 0; i < count; ++i)
			if (callable(ptr[i]))
				return i;
		return count;
	}
	template<typename T, AllocatorType Allocator>
	inline auto Array<T, Allocator>::FindIterator(const T& value) -> Iterator requires std::equality_comparable<StoredType>
	{
		StoredType* end = ptr + count;
		for (auto it = ptr; it != end; ++it)
			if (*it == static_cast<const StoredType&>(value))
				return Iterator(it);

		return Iterator();
	}
	template<typename T, AllocatorType Allocator>
	template<typename M, typename C> requires std::equality_comparable<M>
	inline auto Blaze::Array<T, Allocator>::FindIterator(const M C::* memberToCompare, const M& value) -> Iterator
{
	StoredType* end = ptr + count;
	for (auto it = ptr; it != end; ++it)
		if (it->*memberToCompare == value)
			return Iterator(it);

	return Iterator();
}
	template<typename T, AllocatorType Allocator>
	template<typename Callable> requires std::invocable<Callable, const T&>&& std::convertible_to<std::invoke_result_t<Callable, const T&>, bool>
	inline auto Array<T, Allocator>::FindIterator(const Callable& callable) -> Iterator
	{
		StoredType* end = ptr + count;
		for (auto it = ptr; it != end; ++it)
			if (callable(*it))
				return Iterator(it);

		return Iterator();
	}
	template<typename T, AllocatorType Allocator>
	inline auto Array<T, Allocator>::FindIterator(const T& value) const -> ConstIterator requires std::equality_comparable<StoredType>
	{
		const StoredType* end = ptr + count;
		for (auto it = ptr; it != end; ++it)
			if (*it == static_cast<const StoredType&>(value))
				return ConstIterator(it);

		return ConstIterator();
	}
	template<typename T, AllocatorType Allocator>
	template<typename M, typename C> requires std::equality_comparable<M>
	inline auto Blaze::Array<T, Allocator>::FindIterator(const M C::* memberToCompare, const M& value) const -> ConstIterator
{
	const StoredType* end = ptr + count;
	for (auto it = ptr; it != end; ++it)
		if (it->*memberToCompare == value)
			return ConstIterator(it);

	return ConstIterator();
}
	template<typename T, AllocatorType Allocator>
	template<typename Callable> requires std::invocable<Callable, const T&>&& std::convertible_to<std::invoke_result_t<Callable, const T&>, bool>
	inline auto Array<T, Allocator>::FindIterator(const Callable& callable) const -> ConstIterator
	{
		const StoredType* end = ptr + count;
		for (auto it = ptr; it != end; ++it)
			if (callable(*it))
				return ConstIterator(it);

		return ConstIterator();
	}
	template<typename T, AllocatorType Allocator>
	inline T& Array<T, Allocator>::operator[](uintMem i)
	{
#ifdef BLAZE_INVALID_ITERATOR_CHECK
		if (i >= count)
			BLAZE_LOG_FATAL("Invalid index");
#endif

		return ptr[i];
	}
	template<typename T, AllocatorType Allocator>
	inline const T& Array<T, Allocator>::operator[](uintMem i) const
	{
#ifdef BLAZE_INVALID_ITERATOR_CHECK
		if (i >= count)
			BLAZE_LOG_FATAL("Invalid index");
#endif
		return ptr[i];
	}
	template<typename T, AllocatorType Allocator>
	inline auto Array<T, Allocator>::Ptr() -> StoredType*
	{
		return ptr;
	}
	template<typename T, AllocatorType Allocator>
	inline auto Array<T, Allocator>::Ptr() const -> const StoredType*
	{
		return ptr;
	}
	template<typename T, AllocatorType Allocator>
	inline auto Array<T, Allocator>::Begin() -> StoredType*
	{
		return ptr;
	}
	template<typename T, AllocatorType Allocator>
	inline auto Array<T, Allocator>::Begin() const -> const StoredType*
	{
		return ptr;
	}
	template<typename T, AllocatorType Allocator>
	inline auto Array<T, Allocator>::End() -> StoredType*
	{
		return ptr + count;
	}
	template<typename T, AllocatorType Allocator>
	inline auto Array<T, Allocator>::End() const -> const StoredType*
	{
		return ptr + count;
	}
	template<typename T, AllocatorType Allocator>
	inline T& Array<T, Allocator>::First()
	{
#ifdef BLAZE_INVALID_ITERATOR_CHECK
		if (count == 0)
			BLAZE_LOG_FATAL("Array is empty");
#endif

		return ptr[0];
	}
	template<typename T, AllocatorType Allocator>
	inline const T& Array<T, Allocator>::First() const
	{
#ifdef BLAZE_INVALID_ITERATOR_CHECK
		if (count == 0)
			BLAZE_LOG_FATAL("Array is empty");
#endif

		return ptr[0];
	}
	template<typename T, AllocatorType Allocator>
	inline T& Array<T, Allocator>::Last()
	{
#ifdef BLAZE_INVALID_ITERATOR_CHECK
		if (count == 0)
			BLAZE_LOG_FATAL("Array is empty");
#endif

		return ptr[count - 1];
	}
	template<typename T, AllocatorType Allocator>
	inline const T& Array<T, Allocator>::Last() const
	{
#ifdef BLAZE_INVALID_ITERATOR_CHECK
		if (count == 0)
			BLAZE_LOG_FATAL("Array is empty");
#endif

		return ptr[count - 1];
	}
	template<typename T, AllocatorType Allocator>
	inline Array<T, Allocator>::Iterator Array<T, Allocator>::GetIterator(uintMem index)
	{
#ifdef BLAZE_INVALID_ITERATOR_CHECK
		if (index >= count)
			BLAZE_LOG_FATAL("Index out of range");
#endif
		return Iterator(ptr + index);
	}
	template<typename T, AllocatorType Allocator>
	inline Array<T, Allocator>::ConstIterator Array<T, Allocator>::GetIterator(uintMem index) const
	{
#ifdef BLAZE_INVALID_ITERATOR_CHECK
		if (index >= count)
			BLAZE_LOG_FATAL("Index out of range");
#endif
		return ConstIterator(ptr + index);
	}
	template<typename T, AllocatorType Allocator>
	inline Array<T, Allocator>::Iterator Array<T, Allocator>::FirstIterator()
	{
		return Iterator(ptr);
	}
	template<typename T, AllocatorType Allocator>
	inline Array<T, Allocator>::ConstIterator Array<T, Allocator>::FirstIterator() const
	{
		return ConstIterator(ptr);
	}
	template<typename T, AllocatorType Allocator>
	inline Array<T, Allocator>::Iterator Array<T, Allocator>::LastIterator()
	{
		return Iterator(ptr + count - 1);
	}
	template<typename T, AllocatorType Allocator>
	inline Array<T, Allocator>::ConstIterator Array<T, Allocator>::LastIterator() const
	{
		return ConstIterator(ptr + count - 1);
	}
	template<typename T, AllocatorType Allocator>
	inline Array<T, Allocator>::Iterator Array<T, Allocator>::AheadIterator()
	{
		return Iterator(ptr - 1);
	}
	template<typename T, AllocatorType Allocator>
	inline Array<T, Allocator>::ConstIterator Array<T, Allocator>::AheadIterator() const
	{
		return ConstIterator(ptr - 1);
	}
	template<typename T, AllocatorType Allocator>
	inline Array<T, Allocator>::Iterator Array<T, Allocator>::BehindIterator()
	{
		return Iterator(ptr + count);
	}
	template<typename T, AllocatorType Allocator>
	inline Array<T, Allocator>::ConstIterator Array<T, Allocator>::BehindIterator() const
	{
		return ConstIterator(ptr + count);
	}
	template<typename T, AllocatorType Allocator>
	inline Array<T, Allocator>::operator ArrayView<T>() const
	{
		return ArrayView<T>(ptr, count);
	}
	template<typename T, AllocatorType Allocator>
	inline bool Array<T, Allocator>::operator==(const ArrayView<T>& other) const requires std::equality_comparable<typename Array<T, Allocator>::StoredType>
	{
		if (count != other.Count())
			return false;

		auto const end = ptr + count;
		auto it1 = ptr;
		auto it2 = other.Ptr();

		while (it1 != end)
		{
			if (!(*it1 == *it2))
				return false;

			++it1;
			++it2;
		}

		return true;
	}
	template<typename T, AllocatorType Allocator>
	inline Array<T, Allocator>& Array<T, Allocator>::operator=(const Array& other) requires std::copy_constructible<typename Array<T, Allocator>::StoredType>&& std::assignable_from<typename Array<T, Allocator>::StoredType&, const typename Array<T, Allocator>::StoredType&>
	{
		CopyAssign(other.ptr, other.count);

		return *this;
	}
	template<typename T, AllocatorType Allocator>
	inline Array<T, Allocator>& Array<T, Allocator>::operator=(Array&& other) noexcept
	{
		if (this == &other)
			return *this;

		Clear();

		ptr = other.ptr;
		count = other.count;
		reserved = other.reserved;
		other.ptr = nullptr;
		other.count = 0;
		other.reserved = 0;

		return *this;
	}
	template<typename T, AllocatorType Allocator>
	template<typename T2, AllocatorType Allocator2> requires IsConvertibleTo<const T2&, typename Array<T, Allocator>::StoredType> && std::assignable_from<typename Array<T, Allocator>::StoredType&, const T2&>
	inline Array<T, Allocator>& Array<T, Allocator>::operator=(const Array<T2, Allocator2>& other)
	{
		CopyAssign(other.ptr, other.count);

		return *this;
	}
	template<typename T, AllocatorType Allocator>
	template<typename T2> requires IsConvertibleTo<const T2&, typename Array<T, Allocator>::StoredType>&& std::assignable_from<typename Array<T, Allocator>::StoredType&, const T2&>
	inline Array<T, Allocator>& Array<T, Allocator>::operator=(const ArrayView<T2>& other)
	{
		CopyAssign(other.Ptr(), other.Count());

		return *this;
	}
	template<typename T, AllocatorType Allocator>
	template<typename T2> requires IsConvertibleTo<const T2&, typename Array<T, Allocator>::StoredType>
	inline void Array<T, Allocator>::CopyConstructUnsafe(const T2* src, uintMem count)
	{
		if (count != 0)
		{
			if (auto newPtr = ReallocateUnsafe(count))
			{
				allocator.Free(ptr);

				ptr = newPtr;
			}

			for (uintMem i = 0; i < count; ++i)
				if constexpr (IsConstructibleFrom<T, T2>)
					std::construct_at(ptr + i, src[i]);
				else
					std::construct_at(ptr + i, static_cast<T>(src[i]));

			this->count = count;
		}
		else
		{
			allocator.Free(ptr);
			this->count = 0;
			this->ptr = nullptr;
		}
	}
	template<typename T, AllocatorType Allocator>
	template<typename T2> requires IsConvertibleTo<const T2&, typename Array<T, Allocator>::StoredType> && std::assignable_from<typename Array<T, Allocator>::StoredType&, const T2&>
	inline void Array<T, Allocator>::CopyAssign(const T2* src, uintMem newCount)
	{
		if (newCount != 0)
		{
			if (auto newPtr = ReallocateUnsafe(newCount))
			{
				//Constructed before the old elements are destroyed, because 'src' might point into them
				for (uintMem i = 0; i < newCount; ++i)
					if constexpr (IsConstructibleFrom<T, T2>)
						std::construct_at(newPtr + i, src[i]);
					else
						std::construct_at(newPtr + i, static_cast<T>(src[i]));

				std::destroy_n(ptr, count);
				allocator.Free(ptr);

				ptr = newPtr;
			}
			//StoredType& is checked, not T. std::assignable_from requires an lvalue reference on the left side, so with T it was
			//always false for non-reference types and every element went through a temporary
			else if (count > newCount)
			{
				for (uintMem i = 0; i < newCount; ++i)
					if constexpr (std::assignable_from<StoredType&, const T2&>)
						ptr[i] = src[i];
					else
						ptr[i] = static_cast<T>(src[i]);

				std::destroy_n(ptr + newCount, count - newCount);
			}
			else
			{
				for (uintMem i = 0; i < count; ++i)
					if constexpr (std::assignable_from<StoredType&, const T2&>)
						ptr[i] = src[i];
					else
						ptr[i] = static_cast<T>(src[i]);

				for (uintMem i = count; i < newCount; ++i)
					if constexpr (IsConstructibleFrom<T, T2>)
						std::construct_at(ptr + i, src[i]);
					else
						std::construct_at(ptr + i, static_cast<T>(src[i]));
			}

			this->count = newCount;
		}
		else
			Clear(); //Also resets 'reserved', otherwise the next assignment would reuse the freed buffer
	}
	template<typename T, AllocatorType Allocator>
	inline auto Array<T, Allocator>::ReallocateUnsafe(uintMem newCount) -> StoredType*
	{
		if (reserved == 0)
		{
			reserved = newCount;
		}
		else if (newCount > reserved)
		{
			reserved *= 2;

			while (newCount > reserved)
				reserved *= 2;
		}
		//Shrinks only when elements are removed and at most a quarter of the capacity would be used. A buffer that got
		//big is likely to be needed again, so it isn't shrunk sooner
		else if (newCount < count && newCount * 4 <= reserved)
		{
			if (newCount == 0)
				return nullptr;

			reserved = (reserved + 3) / 4;

			while (newCount * 4 <= reserved)
				reserved = (reserved + 3) / 4;
		}
		else
			return nullptr;

		return (StoredType*)allocator.Allocate(reserved * sizeof(StoredType));
	}
}