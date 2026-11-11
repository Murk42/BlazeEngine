#include "pch.h"
#include "BlazeEngine/UI/Core/NodeTreeView.h"
#include "BlazeEngine/UI/Core/Node.h"

namespace Blaze::UI
{
	NodeTreeView::NodeTreeView()
		: first(nullptr), last(nullptr)
	{
	}
	NodeTreeView::NodeTreeView(Node& root)
	{
		first = &root;
		last = &root;
		while (!last->GetChildren().Empty())
			last = &last->GetChildren().Last();
	}
	NodeTreeIterator NodeTreeView::AheadIterator() const
	{
		return {this, nullptr, true, false};
	}
	NodeTreeIterator NodeTreeView::FirstIterator() const
	{
		return {this, first, false , false};
	}
	NodeTreeIterator NodeTreeView::LastIterator() const
	{
		return { this, last, false, false };
	}
	NodeTreeIterator NodeTreeView::BehindIterator() const
	{
		return { this, nullptr, false, true };
	}
	NodeTreeIterator begin(NodeTreeView& view) 
	{
		return view.FirstIterator();
	}
	NodeTreeIterator end(NodeTreeView& view) 
	{
		return view.BehindIterator();
	}
}