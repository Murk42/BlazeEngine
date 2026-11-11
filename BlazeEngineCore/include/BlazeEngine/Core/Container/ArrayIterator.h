#pragma once
#include "BlazeEngine/Core/BlazeEngineCoreDefines.h"
#include "BlazeEngine/Core/Type/TypeTraits.h"
#include "BlazeEngine/Core/Container/ReferenceContainer.h"

namespace Blaze
{
	/*
		Iterator usage:
		Increasing, decreasing or dereferencing the iterator outside of valid range or invalidating the arrays previous buffer while some
		iterators are referencing it cannot be detected if no debugging measures are taken. It is up to the client to ensure its valid use.

		Null iterators can be created by the default constructor, by copying/assigning an null iterator. They cannot be dereferenced,
		incremented or decremented, it will result in an error or a possible silent fail, depending if the BLAZE_NULL_ITERATOR_CHECK macro
		is defined.

		BLAZE_NULL_ITERATOR_CHECK:
		If BLAZE_NULL_ITERATOR_CHECK is defined, incrementing, decrementing or dereferencing a null array iterator will result in a fatal error.
		Otherwise it will try to continue execution and have a possible silent fail. Having this undefined will slightly improve performance.
		It IS defined in debug mode by default (it isn't defined in release mode).

		No other macros change the array iterator behaviour
	*/
	template<typename T>
	class BLAZE_API ArrayIterator
	{
	public:
		using ValueType = T;
		using StoredType = Conditional<IsReferenceType<T>, const ReferenceContainer<RemoveReference<T>>, T>;	

		ArrayIterator();
		ArrayIterator(const ArrayIterator& other);
		ArrayIterator(StoredType* ptr);
		~ArrayIterator();

		StoredType* Ptr() const;
		bool IsNull() const;

		T& operator*() const;
		RemoveReference<T>* operator->() const;

		ArrayIterator& operator++();
		ArrayIterator operator++(int);
		ArrayIterator& operator--();
		ArrayIterator operator--(int);

		ArrayIterator operator+(intMem offset) const;
		ArrayIterator operator-(intMem offset) const;

		intMem operator-(const ArrayIterator& other) const;

		T& operator[](intMem offset) const;

		ArrayIterator& operator+=(intMem offset);
		ArrayIterator& operator-=(intMem offset);

		bool operator>(const ArrayIterator& other) const;
		bool operator>=(const ArrayIterator& other) const;
		bool operator<(const ArrayIterator& other) const;
		bool operator<=(const ArrayIterator& other) const;

		bool operator==(const ArrayIterator& other) const;
		bool operator!=(const ArrayIterator& other) const;

		operator ArrayIterator<const T>() const;
		operator const RemoveReference<T>* () const;
		operator RemoveReference<T>* () const requires (!IsConstType<T>);

		ArrayIterator& operator=(const ArrayIterator& other);

		//STD compatibility
		using value_type = std::remove_cvref_t<T>;
		using difference_type = intMem;
		using iterator_concept = std::random_access_iterator_tag;
		using iterator_category = std::random_access_iterator_tag;
	private:
		StoredType* ptr;
	};

	template<typename T>
	ArrayIterator<T> operator+(intMem offset, const ArrayIterator<T>& iterator);
}

#include "BlazeEngine/Core/Container/ArrayIteratorImpl.h"