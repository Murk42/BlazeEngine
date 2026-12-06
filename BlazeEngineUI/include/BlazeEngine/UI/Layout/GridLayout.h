#pragma once
#include "BlazeEngine/Core/Container/Array.h"
#include "BlazeEngine/Core/Container/ArrayView.h"
#include "BlazeEngine/UI/Layout/Layout.h"

namespace Blaze::UI
{
	/*
		Places the items in cells, filling each row left to right and the rows top to bottom, in the order the items were
		added. Disabled items don't take a cell.

		A column is as wide as its widest item and a row as tall as its tallest item. A positive cell size component makes
		every column (x) or row (y) exactly that size instead, 0 means sized by the items. Items are measured with the fixed
		cell size available, or unbounded along an axis sized by the items.

		Inside its cell an item is aligned with the horizontal and vertical alignments, Stretch makes it fill the cell.
	*/
	class BLAZE_API GridLayout : public Layout
	{
	public:
		struct Properties
		{
			uint32 columns = 1;
			Vec2f spacing = Vec2f(0.0f, 0.0f);
			Vec2f cellSize = Vec2f(0.0f, 0.0f);
			LayoutAlignment horizontalAlignment = LayoutAlignment::Start;
			LayoutAlignment verticalAlignment = LayoutAlignment::Start;
			LayoutSizing xSizing = LayoutSizing::Fixed;
			LayoutSizing ySizing = LayoutSizing::Fixed;
			LayoutPadding padding = { 0, 0, 0, 0 };
		};

		/*
			Applies every setting in 'properties', each checked like its setter
		*/
		GridLayout(Node& owner, const Properties& properties);
		/*
			Applies 'properties' and adds 'items' in the given order. Grid items have no settings of their own, so they are
			plain nodes. The items must already exist, so the layout is constructed after them
		*/
		GridLayout(Node& owner, const Properties& properties, ArrayView<Node&> items);
		~GridLayout() override;

		void AddItem(Node& node);

		void SetColumns(uint32 newColumns);
		inline uint32 GetColumns() const { return columns; }
		void SetSpacing(Vec2f newSpacing);
		inline Vec2f GetSpacing() const { return spacing; }
		void SetCellSize(Vec2f newCellSize);
		inline Vec2f GetCellSize() const { return cellSize; }
		void SetAlignment(LayoutAlignment newHorizontalAlignment, LayoutAlignment newVerticalAlignment);
		inline LayoutAlignment GetHorizontalAlignment() const { return horizontalAlignment; }
		inline LayoutAlignment GetVerticalAlignment() const { return verticalAlignment; }
	protected:
		Vec2f MeasureContent(Vec2f available) override;
		void ArrangeContent(Vec2f origin, Vec2f size) override;
		void EraseItem(Node& node) override;
	private:
		Array<Node&> items;
		uint32 columns;
		Vec2f spacing;
		Vec2f cellSize;
		LayoutAlignment horizontalAlignment;
		LayoutAlignment verticalAlignment;

		//Filled by MeasureCells
		Array<float> columnWidths;
		Array<float> rowHeights;
		Array<Vec2f> itemSizes;

		/*
			Measures the enabled items and fills columnWidths, rowHeights and itemSizes. Returns the size of all the cells
			with the spacing between them
		*/
		Vec2f MeasureCells();
	};
}
