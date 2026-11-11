#include "pch.h"
#include "BlazeEngine/UI/Core/NodeTreeIterator.h"
#include "BlazeEngine/UI/Core/NodeTreeView.h"
#include "BlazeEngine/Core/Debug/Logger.h"
#include "BlazeEngine/UI/Core/Node.h"

namespace Blaze::UI
{
	NodeTreeIterator::NodeTreeIterator()
		: ptr(nullptr), tree(nullptr), ahead(false), behind(false)
	{
	}
	NodeTreeIterator::NodeTreeIterator(const NodeTreeView* tree, Node* ptr, bool ahead, bool behind)
		: ptr(ptr), tree(tree), ahead(ahead), behind(behind)
	{
		if (tree == nullptr)
		{
			this->ptr = nullptr;
			this->ahead = false;
			this->behind = false;
		}
	}
	Node* NodeTreeIterator::Ptr() const
	{
		return ahead || behind ? nullptr : ptr;
	}
	bool NodeTreeIterator::IsNull() const
	{
		return ptr == nullptr || ahead || behind;
	}
	Node& NodeTreeIterator::operator*() const
	{
#ifdef BLAZE_NULL_ITERATOR_CHECK
		if (ptr == nullptr || ahead || behind)
			BLAZE_LOG_FATAL("Dereferencing a null iterator");
#endif

		return *ptr;
	}
	Node* NodeTreeIterator::operator->() const
	{
#ifdef BLAZE_NULL_ITERATOR_CHECK
		if (tree == nullptr || ptr == nullptr || ahead || behind)
			BLAZE_LOG_FATAL("Dereferencing a null iterator");
#endif

		return ptr;
	}
	NodeTreeIterator& NodeTreeIterator::operator++()
	{
#ifdef BLAZE_NULL_ITERATOR_CHECK
		if (tree == nullptr || behind || ptr == nullptr && !ahead)
			BLAZE_LOG_FATAL("Incrementing a invalid iterator");
#endif	

		if (ahead)
		{
			ptr = tree->first;
			ahead = false;
		}
		else
		{
			if (ptr == tree->last)
				ptr = nullptr;
			else
				ptr = ptr->GetNextNodeInTree();

			if (ptr == nullptr)
				behind = true;
		}

		return *this;
	}
	NodeTreeIterator NodeTreeIterator::operator++(int)
	{
		NodeTreeIterator old = *this;

		operator++();

		return old;
	}
	NodeTreeIterator& NodeTreeIterator::operator--()
	{
#ifdef BLAZE_NULL_ITERATOR_CHECK
		if (tree == nullptr || ahead || ptr == nullptr && !behind)
			BLAZE_LOG_FATAL("Decrementing a invalid iterator");
#endif	

		if (behind)
		{
			ptr = tree->last;
			behind = false;
		}
		else
		{
			if (ptr == tree->first)
				ptr = nullptr;
			else
				ptr = ptr->GetPreviousNodeInTree();

			if (ptr == nullptr)
				ahead = true;
		}

		return *this;
	}
	NodeTreeIterator NodeTreeIterator::operator--(int)
	{
		NodeTreeIterator old = *this;

		operator--();

		return old;
	}
	bool NodeTreeIterator::operator==(const NodeTreeIterator& other) const
	{
		if (tree != other.tree)
			BLAZE_LOG_FATAL("Comparing two node tree iterators from different trees");

		return ptr == other.ptr && ahead == other.ahead && behind == other.behind;
	}
	bool NodeTreeIterator::operator!=(const NodeTreeIterator& other) const
	{
		if (tree != other.tree)
			BLAZE_LOG_FATAL("Comparing two node tree iterators from different trees");

		return !operator==(other);
	}
}