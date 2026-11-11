#pragma once

namespace Blaze::UI
{
	class NodeTreeView;
	class Node;

	class BLAZE_API NodeTreeIterator
	{
	public:
		using difference_type = std::ptrdiff_t;
		using value_type = Node;

		NodeTreeIterator();
		NodeTreeIterator(const NodeTreeIterator& other) = default;

		Node* Ptr() const;
		bool IsNull() const;

		Node& operator*() const;
		Node* operator->() const;

		NodeTreeIterator& operator++();
		NodeTreeIterator operator++(int);
		NodeTreeIterator& operator--();
		NodeTreeIterator operator--(int);

		bool operator==(const NodeTreeIterator& other) const;
		bool operator!=(const NodeTreeIterator& other) const;

		NodeTreeIterator& operator=(const NodeTreeIterator& other) = default;
	private:
		Node* ptr;
		const NodeTreeView* tree;
		bool ahead : 1;
		bool behind : 1;

		NodeTreeIterator(const NodeTreeView* tree, Node* ptr, bool ahead, bool behind);

		friend class NodeTreeView;
	};
}