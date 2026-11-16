#include "pch.h"
#include "BlazeEngine/UI/Core/Node.h"
#include "BlazeEngine/UI/Core/Screen.h"
#include "BlazeEngine/Core/Math/Shapes.h"
#include "BlazeEngine/Core/Math/Math.h"

namespace Blaze::UI
{
	namespace
	{
		//Guaranteed to return a non-nullptr value
		Node& GetNodeSubTreeTail(Node& node)
		{
			Node* subTreeTail = &node;
			while (!subTreeTail->GetChildren().Empty())
				subTreeTail = &subTreeTail->GetChildren().Last();

			return *subTreeTail;
		}
	}

	Node::Node(Screen& screen) :
		screen(screen),
		parent(nullptr), next(nullptr), prev(nullptr),
		scale(1.0f), finalScale(1.0f), clipRect(NodeClipRect::Unbounded()),
		isScreen(false), clipChildren(false),
		enabled(true), enabledFlag(true),
		transformDirty(true), finalTransformDirty(true), renderDataDirty(true),
		descendantTransformDirty(false), descendantFinalTransformDirty(false), descendantRenderDataDirty(false)
	{
	}
	void Node::InsertIntoTree(Node& target, Node& subtreeHead, Node& subtreeTail)
	{
		Node& newPrevNode = GetNodeSubTreeTail(target);
		Node* newNextNode = newPrevNode.next;

		subtreeHead.parent = &target;
		subtreeHead.prev = &newPrevNode;
		subtreeTail.next = newNextNode;

		newPrevNode.next = &subtreeHead;
		if (newNextNode != nullptr)
			newNextNode->prev = &subtreeTail;

		target.children.AddBack(subtreeHead);
	}
	//Leaves the node in an inconsistent state - the parent is nullptr
	void Node::RemoveFromTree(Node& subtreeHead, Node& subtreeTail)
	{
		subtreeHead.parent->children.Erase(subtreeHead);

		if (subtreeHead.prev != nullptr)
			subtreeHead.prev->next = subtreeTail.next;
		if (subtreeTail.next != nullptr)
			subtreeTail.next->prev = subtreeHead.prev;

		subtreeHead.prev = nullptr;
		subtreeTail.next = nullptr;
		subtreeHead.parent = nullptr;
	}
	Node::Node(Node& parent) 
		: Node(parent.GetScreen())
	{
		InsertIntoTree(parent, *this, GetNodeSubTreeTail(*this));
		
		MarkRenderDataDirty();
		MarkTransformDirty();
		MarkFinalTransformDirty();

		PropagateEnabledState();

		screen.OnNodeCreated(*this);

		parent.ChildChanged({
			.type = ChildChangedSignal::Type::ChildAdded,
			.node = parent,
			.child = *this
			});
	}
	Node::Node(Node& parent, const NodeTransform& transform)
		: Node(parent)
	{
		this->transform = transform;
	}
	Node::~Node()
	{
		if (!children.Empty())
		{
			BLAZE_LOG_ERROR("Destroying a node before destroying its children");
		}
		
		if (parent != nullptr)
		{
			parent->ChildChanged({
				.type = ChildChangedSignal::Type::ChildRemoved,
				.node = *parent,
				.child = *this
				});

			screen.OnNodeDestroyed(*this);

			RemoveFromTree(*this, GetNodeSubTreeTail(*this));
		}
	}
	Node::HitStatus Node::HitTest(Vec2f localSpacePos)
	{
		if (localSpacePos.x >= 0.0f && localSpacePos.y >= 0.0f && localSpacePos.x < transform.size.x && localSpacePos.y < transform.size.y)
			return HitStatus::HitBlocking;

		return HitStatus::NotHit;
	}
	Screen& Node::GetScreen() const
	{
		return screen;
	}
	void Node::SetScale(float newScale)
	{
		scale = newScale;
		MarkFinalTransformDirty();
	}
	void Node::SetTransform(const NodeTransform& newTransform)
	{
		transform = newTransform;
		MarkFinalTransformDirty();
	}
	Vec2f Node::TransformFromLocalToFinalSpace(Vec2f point) const
	{
		//Inverse of TransformFromFinalToLocalSpace: scale, rotate into the final frame, then offset by the final position
		const Vec2f scaled = point * finalScale;
		return finalTransform.position + finalTransform.Right() * scaled.x + finalTransform.Up() * scaled.y;
	}
	Vec2f Node::TransformFromFinalToLocalSpace(Vec2f point) const
	{
		const Vec2f out = (point - finalTransform.position) / finalScale;
		return { finalTransform.Right().DotProduct(out), finalTransform.Up().DotProduct(out) };
	}
	void Node::SetEnabledFlag(bool newEnabledFlag)
	{
		if (enabledFlag == newEnabledFlag)
			return;

		bool oldEnabled = enabled;

		enabledFlag = newEnabledFlag;		

		PropagateEnabledState();

		//While the subtree was disabled Screen::CleanSubtree skipped it, but its ancestors still cleared their descendant
		//dirty flags, so pending changes in the subtree would never be processed. Marking the final transform dirty makes
		//the next update recompute the whole subtree
		if (!oldEnabled && enabled)
			MarkFinalTransformDirty();

		if (oldEnabled != enabled)
			screen.SubtreeEnabledStateChanged(Screen::SubtreeEnabledStateChangedSignal{ .screen = screen, .node = *this });
	}
	void Node::SetClipChildrenFlag(bool newClipChildrenFlag)
	{
		if (clipChildren == newClipChildrenFlag)
			return;

		clipChildren = newClipChildrenFlag;

		//Updating the final transform recomputes the clip rects of the whole subtree
		MarkFinalTransformDirty();
	}
	NodeClipRect Node::GetChildrenClipRect() const
	{
		if (!clipChildren)
			return clipRect;

		return clipRect.Intersect({ .min = { 0.0f, 0.0f }, .max = finalTransform.size });
	}
	NodeTreeView Node::GetTree()
	{
		return { *this};
	}
	void Node::MarkTransformDirty()
	{
		transformDirty= true;

		auto it = parent;
		while (it != nullptr)
		{
			if (it->descendantTransformDirty == true)
				break;

			it->descendantTransformDirty = true;
			it = it->parent;
		}
	}
	void Node::MarkRenderDataDirty()
	{
		renderDataDirty = true;

		auto it = parent;
		while (it != nullptr)
		{
			if (it->descendantRenderDataDirty== true)
				break;

			it->descendantRenderDataDirty = true;
			it = it->parent;
		}
	}
	void Node::AddComponent(Component& component)
	{
		components.AddBack(component);
	}
	void Node::RemoveComponent(Component& component)
	{
		components.Erase(component);
	}
	void Node::MarkFinalTransformDirty()
	{
		finalTransformDirty = true;

		auto it = parent;
		while (it != nullptr)
		{
			if (it->descendantFinalTransformDirty == true)
				break;

			it->descendantFinalTransformDirty = true;
			it = it->parent;
		}
	}
	void Node::PropagateEnabledState()
	{
		const bool newEnabled = enabledFlag && (parent == nullptr ? true : parent->enabled);

		if (enabled != newEnabled)
		{
			enabled = newEnabled;			

			EnabledStateChanged(*this);

			for (auto& child : GetChildren())
				child.PropagateEnabledState();
		}
	}
}