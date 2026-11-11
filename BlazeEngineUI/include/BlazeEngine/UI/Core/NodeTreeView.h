#pragma once
#include "BlazeEngine/UI/Core/NodeTreeIterator.h"

namespace Blaze::UI
{
	//This class is used to iterate over the node tree
	class BLAZE_API NodeTreeView
	{
	public:
		NodeTreeView();
		NodeTreeView(const NodeTreeView&) = default;
		NodeTreeView(Node& node);

		inline Node* GetRootNode() const { return first; }

		NodeTreeIterator AheadIterator() const;
		NodeTreeIterator FirstIterator() const;
		NodeTreeIterator LastIterator() const;
		NodeTreeIterator BehindIterator() const;

		NodeTreeView& operator=(const NodeTreeView& other) = default;
	private:
		Node* first;
		Node* last;

		friend class NodeTreeIterator;
	};

	NodeTreeIterator begin(NodeTreeView& view);
	NodeTreeIterator end(NodeTreeView& view);
}