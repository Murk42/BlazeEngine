#pragma once
#include "BlazeEngine/Core/Container/Array.h"
#include "BlazeEngine/Core/Container/ArrayView.h"
#include "BlazeEngine/UI/Layout/Layout.h"

namespace Blaze::UI
{
	/*
		Places the items one after another, top to bottom or left to right, in the order they were added.

		Main axis (the stacking direction): an item with weight 0 takes the size it asks for. When the main axis is bounded
		(a fixed size, or a fitted size with bounded space available), the space left over after those items and the
		spacing is shared between the items with a positive weight, in proportion to their weights, and the stack fills
		that space. When it's unbounded, weighted items take the size they ask for too.
		Cross axis: every item is aligned with the cross alignment, Stretch makes it as wide (or tall) as the content box.

		Items are measured with the content box's cross size available, so a Label in a vertical stack wraps to the stack's
		width. The main axis is unbounded, except for weighted items which get their share.
	*/
	class BLAZE_API StackLayout : public Layout
	{
	public:
		enum class Direction : uint8
		{
			//Top to bottom
			Vertical,
			//Left to right
			Horizontal,
		};
		struct Properties
		{
			Direction direction = Direction::Vertical;
			float spacing = 0.0f;
			LayoutAlignment crossAlignment = LayoutAlignment::Start;
			LayoutSizing xSizing = LayoutSizing::Fixed;
			LayoutSizing ySizing = LayoutSizing::Fixed;
			LayoutPadding padding = { 0, 0, 0, 0 };
		};
		struct ItemData
		{
			Node& item;
			float weight = 0.0f;
		};

		/*
			Applies every setting in 'properties', each checked like its setter
		*/
		StackLayout(Node& owner, const Properties& properties);
		/*
			Applies 'properties' and adds 'items' in the given order with their weights. The items must already exist, so
			the layout is constructed after them (e.g. declared after them as a member)
		*/
		StackLayout(Node& owner, const Properties& properties, ArrayView<ItemData> items);
		~StackLayout() override;

		void AddItem(Node& node, float weight = 0.0f);
		void SetItemWeight(Node& node, float weight);

		void SetDirection(Direction newDirection);
		inline Direction GetDirection() const { return direction; }
		void SetSpacing(float newSpacing);
		inline float GetSpacing() const { return spacing; }
		void SetCrossAlignment(LayoutAlignment newCrossAlignment);
		inline LayoutAlignment GetCrossAlignment() const { return crossAlignment; }
	protected:
		Vec2f MeasureContent(Vec2f available) override;
		void ArrangeContent(Vec2f origin, Vec2f size) override;
		void EraseItem(Node& node) override;
	private:
		struct Item
		{
			Node* node;
			float weight;
			//Size given to the item by the last MeasureItems
			Vec2f measuredSize;
		};

		Array<Item> items;
		Direction direction;
		float spacing;
		LayoutAlignment crossAlignment;

		uintMem FindItem(const Node& node) const;
		/*
			Measures the enabled items into their measuredSize, given the content box's main and cross sizes (the main size
			may be infinite). Returns the size of the items with the spacing
		*/
		Vec2f MeasureItems(float mainSize, float crossSize);
	};
}
