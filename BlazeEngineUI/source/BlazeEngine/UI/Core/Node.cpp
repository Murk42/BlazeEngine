#include "pch.h"
#include "BlazeEngine/UI/Core/Node.h"
#include "BlazeEngine/UI/Core/Screen.h"
#include "BlazeEngine/UI/Layout/Layout.h"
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
		layout(nullptr), requestedSize(0.0f, 0.0f),
		scale(1.0f), finalScale(1.0f), clipRect(NodeClipRect::Unbounded()),
		isScreen(false), clipChildren(false), managedByLayout(false),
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
		//Screen::Update iterates the children arrays, adding to them can invalidate the iteration
		if (screen.updating)
			BLAZE_LOG_ERROR("A node was created from within Screen::Update. Create nodes before or after the update");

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

		if (layout != nullptr)
		{
			BLAZE_LOG_ERROR("Destroying a node that still has a layout. A layout must be destroyed before its owner, the layout is detached");
			layout->attached = false;
			layout = nullptr;
		}

		if (parent != nullptr)
		{
			//Screen::Update iterates the children arrays, removing from them can invalidate the iteration
			if (screen.updating)
				BLAZE_LOG_ERROR("A node was destroyed from within Screen::Update. Destroy nodes before or after the update");

			//Removing an item never fails, unlike Layout::RemoveItem which refuses changes during the update
			if (managedByLayout && parent->layout != nullptr)
			{
				parent->layout->EraseItem(*this);
				parent->layout->UnregisterItem(*this);
			}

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

		//The item takes size * scale of its parent's space
		if (managedByLayout)
			parent->MarkTransformDirty();
	}
	void Node::SetTransform(const NodeTransform& newTransform)
	{
		NodeTransform accepted = newTransform;
		const Vec2f currentSize = managedByLayout ? requestedSize : transform.size;

		if (layout != nullptr && layout->attached)
		{
			const bool fitWidth = layout->widthSizing == LayoutSizing::FitContent;
			const bool fitHeight = layout->heightSizing == LayoutSizing::FitContent;

			if ((fitWidth && accepted.size.x != currentSize.x) || (fitHeight && accepted.size.y != currentSize.y))
			{
				BLAZE_LOG_ERROR("The size of a node along an axis its layout fits to content is set by the layout. The new size along that axis is ignored");

				if (fitWidth)
					accepted.size.x = currentSize.x;
				if (fitHeight)
					accepted.size.y = currentSize.y;
			}
		}

		if (managedByLayout)
		{
			if (accepted.position != transform.position || accepted.parentPivot != transform.parentPivot || accepted.pivot != transform.pivot)
				BLAZE_LOG_ERROR("The position, parentPivot and pivot of a layout item are set by the layout. The new values are ignored");

			const bool requestedSizeChanged = accepted.size != requestedSize;

			requestedSize = accepted.size;
			transform.rotation = accepted.rotation;
			MarkFinalTransformDirty();

			//The layout gives the item its size, it needs to run again to take the new requested size into account
			if (requestedSizeChanged)
				parent->MarkTransformDirty();

			return;
		}

		const bool sizeChanged = accepted.size != transform.size;

		transform = accepted;
		MarkFinalTransformDirty();

		//The layout arranges the children in the node's size
		if (sizeChanged && layout != nullptr)
			MarkTransformDirty();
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

		//Disabled items take no space in the layout
		if (oldEnabled != enabled && managedByLayout)
			parent->MarkTransformDirty();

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
	void Node::SetChildrenClip(const NodeChildrenClip& newChildrenClip)
	{
		if (childrenClip == newChildrenClip)
			return;

		if (screen.updating)
		{
			BLAZE_LOG_ERROR("Node::SetChildrenClip can't change the children clip from within Screen::Update, the change could be missed. The change is ignored");
			return;
		}

		childrenClip = newChildrenClip;

		//While the flag is off the region isn't used, SetClipChildrenFlag marks the subtree dirty when it gets turned on
		if (clipChildren)
			MarkFinalTransformDirty();
	}
	NodeClipRect Node::GetChildrenClipRect() const
	{
		if (!clipChildren)
			return clipRect;

		return clipRect.Intersect({
			.min = childrenClip.anchorMin * finalTransform.size + childrenClip.offsetMin * finalScale,
			.max = childrenClip.anchorMax * finalTransform.size + childrenClip.offsetMax * finalScale
			});
	}
	NodeTreeView Node::GetTree()
	{
		return { *this};
	}
	Vec2f Node::Measure(Vec2f available)
	{
		const Vec2f size = managedByLayout ? requestedSize : transform.size;

		if (layout == nullptr)
			return size;

		return layout->MeasureOwner(size, available);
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

		//The transform step can change the size an item asks for (e.g. a Label's text), so its layout has to run again
		if (managedByLayout)
			parent->MarkTransformDirty();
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