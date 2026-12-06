#include "pch.h"
#include "BlazeEngine/UI/Layout/Layout.h"
#include "BlazeEngine/UI/Core/Node.h"
#include "BlazeEngine/UI/Core/Screen.h"
#include <algorithm>
#include <cmath>
#include <limits>

namespace Blaze::UI
{
	namespace
	{
		bool IsValidSize(Vec2f size)
		{
			return std::isfinite(size.x) && std::isfinite(size.y) && size.x >= 0.0f && size.y >= 0.0f;
		}
		bool IsValidScale(float scale)
		{
			return std::isfinite(scale) && scale > 0.0f;
		}
		//Removes 'amount' from an available size, an unbounded (infinite) size stays unbounded
		float Shrink(float available, float amount)
		{
			return std::isinf(available) ? available : std::max(0.0f, available - amount);
		}
	}

	Layout::Layout(Node& owner)
		: owner(owner), padding(), widthSizing(LayoutSizing::Fixed), heightSizing(LayoutSizing::Fixed),
		attached(false), measuring(false), arranging(false)
	{
		if (owner.layout != nullptr)
		{
			BLAZE_LOG_ERROR("A node can have only one layout. The new layout isn't attached and does nothing");
			return;
		}
		if (owner.GetScreen().updating)
		{
			BLAZE_LOG_ERROR("A layout can't be created from within Screen::Update. The new layout isn't attached and does nothing");
			return;
		}

		owner.layout = this;
		attached = true;
		MarkDirty();
	}
	Layout::~Layout()
	{
		if (!attached)
			return;

		//Derived classes unregister their items in their destructors. Items left behind would refer to a destroyed layout
		for (auto& child : owner.GetChildren())
			if (child.managedByLayout)
			{
				BLAZE_LOG_ERROR("A layout was destroyed while it still had items. Layout classes must unregister their items in their destructors");
				UnregisterItem(child);
			}

		owner.layout = nullptr;
	}
	void Layout::SetPadding(const LayoutPadding& newPadding)
	{
		if (!CheckCanChange("set the padding"))
			return;

		if (!CheckSetting(newPadding.left, "padding left") || !CheckSetting(newPadding.top, "padding top") ||
			!CheckSetting(newPadding.right, "padding right") || !CheckSetting(newPadding.bottom, "padding bottom"))
			return;

		if (padding == newPadding)
			return;

		padding = newPadding;
		MarkDirty();
	}
	void Layout::SetSizing(LayoutSizing newWidthSizing, LayoutSizing newHeightSizing)
	{
		if (!CheckCanChange("set the sizing"))
			return;

		if (widthSizing == newWidthSizing && heightSizing == newHeightSizing)
			return;

		widthSizing = newWidthSizing;
		heightSizing = newHeightSizing;
		MarkDirty();
	}
	void Layout::RemoveItem(Node& node)
	{
		if (!CheckCanChange("remove an item"))
			return;

		if (node.parent != &owner || !node.managedByLayout)
		{
			BLAZE_LOG_ERROR("Layout::RemoveItem was called with a node that isn't an item of the layout");
			return;
		}

		EraseItem(node);
		UnregisterItem(node);
	}
	bool Layout::RegisterItem(Node& node)
	{
		if (!CheckCanChange("add an item"))
			return false;

		if (&node == &owner)
		{
			BLAZE_LOG_ERROR("A node can't be an item of its own layout");
			return false;
		}
		if (node.parent != &owner)
		{
			BLAZE_LOG_ERROR("A layout item must be a direct child of the layout's owner");
			return false;
		}
		if (node.managedByLayout)
		{
			BLAZE_LOG_ERROR("The node is already an item of the layout");
			return false;
		}

		node.managedByLayout = true;
		node.requestedSize = node.transform.size;
		MarkDirty();
		return true;
	}
	void Layout::UnregisterItem(Node& node)
	{
		node.managedByLayout = false;

		//The layout may have stretched the node, it gets back the size it asked for
		if (node.transform.size != node.requestedSize)
		{
			node.transform.size = node.requestedSize;
			node.MarkFinalTransformDirty();

			if (node.layout != nullptr)
				node.MarkTransformDirty();
		}

		MarkDirty();
	}
	bool Layout::CheckCanChange(const char* operation) const
	{
		if (!attached)
		{
			BLAZE_LOG_ERROR("Can't {} because the layout isn't attached, its owner already had a layout when it was created", operation);
			return false;
		}
		if (owner.GetScreen().updating)
		{
			BLAZE_LOG_ERROR("Can't {} of a layout from within Screen::Update, the change could be missed. Change layouts before or after the update", operation);
			return false;
		}

		return true;
	}
	bool Layout::CheckSetting(float value, const char* name)
	{
		if (std::isfinite(value) && value >= 0.0f)
			return true;

		BLAZE_LOG_ERROR("The layout {} must be finite and not negative, got {}. The change is ignored", name, value);
		return false;
	}
	void Layout::MarkDirty()
	{
		owner.MarkTransformDirty();
	}
	Vec2f Layout::MeasureItem(Node& item, Vec2f available)
	{
		if (!measuring && !arranging)
		{
			BLAZE_LOG_ERROR("Layout::MeasureItem can only be called from within MeasureContent or ArrangeContent");
			return Vec2f(0.0f, 0.0f);
		}
		if (item.parent != &owner || !item.managedByLayout)
		{
			BLAZE_LOG_ERROR("Layout::MeasureItem was called with a node that isn't an item of the layout");
			return Vec2f(0.0f, 0.0f);
		}
		if (!IsValidScale(item.scale))
		{
			BLAZE_LOG_ERROR("A layout item must have a positive, finite scale, got {}. The item is treated as having no size", item.scale);
			return Vec2f(0.0f, 0.0f);
		}

		//The item is measured before the update reaches it, so its final scale (which text shaping depends on) is updated here
		Screen::CleanNodeFinalScale(item, owner.finalScale);

		const Vec2f size = item.Measure(available / item.scale);

		if (!IsValidSize(size))
		{
			BLAZE_LOG_ERROR("Node::Measure must return a finite, non-negative size, got ({}, {}). The item is treated as having no size", size.x, size.y);
			return Vec2f(0.0f, 0.0f);
		}

		return size * item.scale;
	}
	void Layout::PlaceItem(Node& item, Vec2f position, Vec2f size)
	{
		if (!arranging)
		{
			BLAZE_LOG_ERROR("Layout::PlaceItem can only be called from within ArrangeContent");
			return;
		}
		if (item.parent != &owner || !item.managedByLayout)
		{
			BLAZE_LOG_ERROR("Layout::PlaceItem was called with a node that isn't an item of the layout");
			return;
		}
		if (!IsValidScale(item.scale))
		{
			BLAZE_LOG_ERROR("A layout item must have a positive, finite scale, got {}. The item isn't placed", item.scale);
			return;
		}
		if (!std::isfinite(position.x) || !std::isfinite(position.y) || !IsValidSize(size))
		{
			BLAZE_LOG_ERROR("Layout::PlaceItem needs a finite position and a finite, non-negative size, got ({}, {}) and ({}, {}). The item isn't placed", position.x, position.y, size.x, size.y);
			return;
		}

		NodeTransform newTransform = item.transform;
		newTransform.parentPivot = Vec2f(0.0f, 1.0f);
		newTransform.pivot = Vec2f(0.0f, 1.0f);
		//The position gets multiplied by the item's own final scale, and the size is in the item's local units
		newTransform.position = Vec2f(position.x, -position.y) / item.scale;
		newTransform.size = size / item.scale;

		if (newTransform == item.transform)
			return;

		const bool sizeChanged = newTransform.size != item.transform.size;

		item.transform = newTransform;
		item.MarkFinalTransformDirty();

		//The item's own layout has to arrange in the new size. The owner is being updated right now, so the item is reached
		//later in this update. Marking the item through MarkTransformDirty would also mark the owner's ancestors
		if (sizeChanged && item.layout != nullptr)
		{
			item.transformDirty = true;
			owner.descendantTransformDirty = true;
		}
	}
	void Layout::AlignInSpace(LayoutAlignment alignment, float space, float& offset, float& size)
	{
		switch (alignment)
		{
		case LayoutAlignment::Start:
			offset = 0.0f;
			break;
		case LayoutAlignment::Center:
			offset = (space - size) * 0.5f;
			break;
		case LayoutAlignment::End:
			offset = space - size;
			break;
		case LayoutAlignment::Stretch:
			offset = 0.0f;
			size = space;
			break;
		}
	}
	Vec2f Layout::MeasureOwner(Vec2f ownSize, Vec2f available)
	{
		const bool fitWidth = widthSizing == LayoutSizing::FitContent;
		const bool fitHeight = heightSizing == LayoutSizing::FitContent;

		if (!fitWidth && !fitHeight)
			return ownSize;

		//A fixed axis gives the content the owner's own size, a fitted axis gives it what the owner is given
		const Vec2f contentAvailable = {
			Shrink(fitWidth ? available.x : ownSize.x, padding.left + padding.right),
			Shrink(fitHeight ? available.y : ownSize.y, padding.top + padding.bottom)
		};

		measuring = true;
		Vec2f content = MeasureContent(contentAvailable);
		measuring = false;

		if (!IsValidSize(content))
		{
			BLAZE_LOG_ERROR("Layout::MeasureContent must return a finite, non-negative size, got ({}, {}). The content is treated as having no size", content.x, content.y);
			content = Vec2f(0.0f, 0.0f);
		}

		return {
			fitWidth ? content.x + padding.left + padding.right : ownSize.x,
			fitHeight ? content.y + padding.top + padding.bottom : ownSize.y
		};
	}
	void Layout::Arrange()
	{
		if (!attached)
			return;

		Vec2f size = owner.transform.size;

		//An owner that isn't an item has nothing else sizing it, so the axes fitted to content are measured here. An item
		//owner was already sized by its parent's layout
		if (!owner.managedByLayout)
		{
			const Vec2f measuredSize = MeasureOwner(size, Vec2f(std::numeric_limits<float>::infinity()));

			if (measuredSize != size)
			{
				owner.transform.size = measuredSize;
				owner.MarkFinalTransformDirty();
				size = measuredSize;
			}
		}

		const Vec2f contentSize = {
			std::max(0.0f, size.x - padding.left - padding.right),
			std::max(0.0f, size.y - padding.top - padding.bottom)
		};

		arranging = true;
		ArrangeContent(Vec2f(padding.left, padding.top), contentSize);
		arranging = false;
	}
}
