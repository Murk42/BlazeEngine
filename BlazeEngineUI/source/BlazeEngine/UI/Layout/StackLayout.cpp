#include "pch.h"
#include "BlazeEngine/UI/Layout/StackLayout.h"
#include "BlazeEngine/UI/Core/Node.h"
#include <algorithm>
#include <cmath>
#include <limits>

namespace Blaze::UI
{
	namespace
	{
		constexpr float Unbounded = std::numeric_limits<float>::infinity();

		Vec2f FromAxes(StackLayout::Direction direction, float main, float cross)
		{
			return direction == StackLayout::Direction::Vertical ? Vec2f(cross, main) : Vec2f(main, cross);
		}
		float MainAxis(StackLayout::Direction direction, Vec2f value)
		{
			return direction == StackLayout::Direction::Vertical ? value.y : value.x;
		}
		float CrossAxis(StackLayout::Direction direction, Vec2f value)
		{
			return direction == StackLayout::Direction::Vertical ? value.x : value.y;
		}
	}

	StackLayout::StackLayout(Node& owner, const Properties& properties)
		: Layout(owner), direction(properties.direction), spacing(0.0f), crossAlignment(LayoutAlignment::Start)
	{
		if (CheckSetting(properties.spacing, "spacing"))
			spacing = properties.spacing;

		SetCrossAlignment(properties.crossAlignment);
		SetSizing(properties.xSizing, properties.ySizing);
		SetPadding(properties.padding);
	}
	StackLayout::StackLayout(Node& owner, const Properties& properties, ArrayView<ItemData> items)
		: StackLayout(owner, properties)
	{
		for (auto& item : items)
			AddItem(item.item, item.weight);
	}
	StackLayout::~StackLayout()
	{
		for (auto& item : items)
			UnregisterItem(*item.node);
	}
	void StackLayout::AddItem(Node& node, float weight)
	{
		if (!CheckSetting(weight, "item weight") || !RegisterItem(node))
			return;

		items.AddBack(Item{ .node = &node, .weight = weight, .measuredSize = Vec2f(0.0f, 0.0f) });
	}
	void StackLayout::SetItemWeight(Node& node, float weight)
	{
		if (!CheckCanChange("set an item weight") || !CheckSetting(weight, "item weight"))
			return;

		const uintMem index = FindItem(node);

		if (index == items.Count())
		{
			BLAZE_LOG_ERROR("StackLayout::SetItemWeight was called with a node that isn't an item of the layout");
			return;
		}

		if (items[index].weight == weight)
			return;

		items[index].weight = weight;
		MarkDirty();
	}
	void StackLayout::SetDirection(Direction newDirection)
	{
		if (!CheckCanChange("set the direction") || direction == newDirection)
			return;

		direction = newDirection;
		MarkDirty();
	}
	void StackLayout::SetSpacing(float newSpacing)
	{
		if (!CheckCanChange("set the spacing") || !CheckSetting(newSpacing, "spacing") || spacing == newSpacing)
			return;

		spacing = newSpacing;
		MarkDirty();
	}
	void StackLayout::SetCrossAlignment(LayoutAlignment newCrossAlignment)
	{
		if (!CheckCanChange("set the cross alignment") || crossAlignment == newCrossAlignment)
			return;

		crossAlignment = newCrossAlignment;
		MarkDirty();
	}
	Vec2f StackLayout::MeasureContent(Vec2f available)
	{
		return MeasureItems(MainAxis(direction, available), CrossAxis(direction, available));
	}
	void StackLayout::ArrangeContent(Vec2f origin, Vec2f size)
	{
		const float crossSize = CrossAxis(direction, size);

		MeasureItems(MainAxis(direction, size), crossSize);

		float cursor = 0.0f;

		for (auto& item : items)
		{
			if (!item.node->IsEnabled())
				continue;

			const float itemMain = MainAxis(direction, item.measuredSize);
			float itemCross = CrossAxis(direction, item.measuredSize);
			float crossOffset;
			AlignInSpace(crossAlignment, crossSize, crossOffset, itemCross);

			PlaceItem(*item.node, origin + FromAxes(direction, cursor, crossOffset), FromAxes(direction, itemMain, itemCross));

			cursor += itemMain + spacing;
		}
	}
	Vec2f StackLayout::MeasureItems(float mainSize, float crossSize)
	{
		const Vec2f itemAvailable = FromAxes(direction, Unbounded, crossSize);
		//Weighted items share what's left only when there is a bound to share, otherwise they take the size they ask for
		const bool shareLeftover = std::isfinite(mainSize);

		//First pass: the items that take the size they ask for, and the total weight
		float usedMain = 0.0f;
		float cross = 0.0f;
		float totalWeight = 0.0f;
		uintMem count = 0;

		for (auto& item : items)
		{
			if (!item.node->IsEnabled())
				continue;

			++count;

			if (item.weight > 0.0f && shareLeftover)
			{
				totalWeight += item.weight;
				continue;
			}

			item.measuredSize = MeasureItem(*item.node, itemAvailable);
			usedMain += MainAxis(direction, item.measuredSize);
			cross = std::max(cross, CrossAxis(direction, item.measuredSize));
		}

		if (count > 1)
			usedMain += spacing * static_cast<float>(count - 1);

		if (totalWeight == 0.0f)
			return FromAxes(direction, usedMain, cross);

		//Second pass: the weighted items get their share of the leftover space, and are measured with it available so
		//e.g. a Label wraps to it
		const float leftover = std::max(0.0f, mainSize - usedMain);

		for (auto& item : items)
		{
			if (!item.node->IsEnabled() || item.weight == 0.0f)
				continue;

			const float share = leftover * item.weight / totalWeight;
			const float itemCross = CrossAxis(direction, MeasureItem(*item.node, FromAxes(direction, share, crossSize)));

			item.measuredSize = FromAxes(direction, share, itemCross);
			cross = std::max(cross, itemCross);
		}

		return FromAxes(direction, usedMain + leftover, cross);
	}
	void StackLayout::EraseItem(Node& node)
	{
		const uintMem index = FindItem(node);

		if (index != items.Count())
			items.EraseAt(index);
	}
	uintMem StackLayout::FindItem(const Node& node) const
	{
		return items.Find([&](const Item& item) { return item.node == &node; });
	}
}
