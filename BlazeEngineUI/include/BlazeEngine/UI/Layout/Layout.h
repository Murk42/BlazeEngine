#pragma once
#include "BlazeEngine/Core/BlazeEngineCoreDefines.h"
#include "BlazeEngine/Core/Math/Vector.h"

namespace Blaze::UI
{
	class Node;

	/*
		Space between the owner's edges and the items, in the owner's local units
	*/
	struct BLAZE_API LayoutPadding
	{
		float left = 0.0f;
		float top = 0.0f;
		float right = 0.0f;
		float bottom = 0.0f;

		bool operator==(const LayoutPadding& other) const = default;
		bool operator!=(const LayoutPadding& other) const = default;
	};

	/*
		How a layout sizes its owner along one axis
	*/
	enum class LayoutSizing : uint8
	{
		//The owner keeps the size from its transform, or the size its parent's layout gives it
		Fixed,
		//The owner is sized to fit the items and the padding
		FitContent,
	};

	/*
		Where an item is placed along one axis inside the space the layout gives it
	*/
	enum class LayoutAlignment : uint8
	{
		//Left or top
		Start,
		Center,
		//Right or bottom
		End,
		//The item is resized to fill the space
		Stretch,
	};

	/*
		Base class of objects that position some or all of the children of a node, the owner. A layout attaches itself to the
		owner when constructed and detaches when destroyed. Children of the owner that aren't items keep their own transforms.

		Items are placed top-down and left-to-right, in the owner's local units. An item takes the size it asks for through
		Node::Measure, unless the layout stretches it. Disabled items take no space.

		Layouts run from within Screen::Update, at the owner's step, before the final transforms of the owner and its children
		are computed, so the result is visible in the same frame.

		Contracts, a broken contract is logged as an error and the offending call does nothing:
		- a node has at most one layout, and a layout must be destroyed before its owner
		- items are direct children of the owner, the owner isn't its own item and a node is an item at most once
		- the items and settings of a layout aren't changed from within Screen::Update (e.g. a FinalTransformUpdated handler)
		- while a node is an item, its position, parentPivot and pivot are set by the layout. Its size is the size it asks
		  for, the layout can stretch it
		- the size of the owner along a FitContent axis is set by the layout
		- settings (padding, spacing, weights, cell sizes) are finite and not negative
		- an item has a positive scale and its Measure returns a finite, non-negative size
	*/
	class BLAZE_API Layout
	{
	public:
		explicit Layout(Node& owner);
		Layout(const Layout&) = delete;
		Layout(Layout&&) = delete;
		virtual ~Layout();

		inline Node& GetOwner() const { return owner; }
		/*
			A layout isn't attached when its owner already had a layout. A detached layout does nothing
		*/
		inline bool IsAttached() const { return attached; }

		void SetPadding(const LayoutPadding& newPadding);
		inline const LayoutPadding& GetPadding() const { return padding; }
		void SetSizing(LayoutSizing newWidthSizing, LayoutSizing newHeightSizing);
		inline LayoutSizing GetWidthSizing() const { return widthSizing; }
		inline LayoutSizing GetHeightSizing() const { return heightSizing; }

		/*
			Removes the node from the items. The node keeps its last position and gets back the size it asked for
		*/
		void RemoveItem(Node& node);

		Layout& operator=(const Layout&) = delete;
		Layout& operator=(Layout&&) = delete;
	protected:
		/*
			Checks the item contracts and marks the node as an item. Derived classes call it before storing the node. Returns
			false if a contract is broken, the error is already logged
		*/
		bool RegisterItem(Node& node);
		/*
			Clears the item state of the node. Derived classes call it in their destructors for every item they still hold
		*/
		void UnregisterItem(Node& node);
		/*
			Returns false and logs an error if the layout can't be changed right now. 'operation' describes the change, e.g.
			"set the spacing"
		*/
		bool CheckCanChange(const char* operation) const;
		/*
			Returns false and logs an error if 'value' isn't finite or is negative. 'name' names the value, e.g. "spacing"
		*/
		static bool CheckSetting(float value, const char* name);
		/*
			Makes the layout run again in the next Screen::Update
		*/
		void MarkDirty();

		/*
			Returns the size the item asks for when given 'available' space, both in the owner's local units. An infinite axis
			of 'available' means unbounded. Only valid from within MeasureContent and ArrangeContent
		*/
		Vec2f MeasureItem(Node& item, Vec2f available);
		/*
			Places the item with its top-left corner at 'position', measured from the owner's top-left with y growing down,
			and resizes it to 'size'. Both in the owner's local units. Only valid from within ArrangeContent
		*/
		void PlaceItem(Node& item, Vec2f position, Vec2f size);
		/*
			Aligns something of size 'size' in a space of size 'space' along one axis. Sets 'offset' from the start of the
			space, and sets 'size' to 'space' for Stretch
		*/
		static void AlignInSpace(LayoutAlignment alignment, float space, float& offset, float& size);

		/*
			Returns the size of the items, without padding, when given 'available' space for them. An infinite axis of
			'available' means unbounded
		*/
		virtual Vec2f MeasureContent(Vec2f available) = 0;
		/*
			Places the items in the content box, which has its top-left corner at 'origin' and has the size 'size'
		*/
		virtual void ArrangeContent(Vec2f origin, Vec2f size) = 0;
		/*
			Removes the node from the derived class's storage. The base class handles the checks and the item state
		*/
		virtual void EraseItem(Node& node) = 0;
	private:
		Node& owner;
		LayoutPadding padding;
		LayoutSizing widthSizing;
		LayoutSizing heightSizing;

		bool attached : 1;
		bool measuring : 1;
		bool arranging : 1;

		/*
			Size of the owner, given the size it asks for itself ('ownSize') and the available space. The axes fitted to
			content are replaced by the content size plus padding
		*/
		Vec2f MeasureOwner(Vec2f ownSize, Vec2f available);
		/*
			Called by Screen at the owner's transform step
		*/
		void Arrange();

		friend class Node;
		friend class Screen;
	};
}
