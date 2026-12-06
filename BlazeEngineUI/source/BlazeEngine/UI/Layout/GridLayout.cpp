#include "pch.h"
#include "BlazeEngine/UI/Layout/GridLayout.h"
#include "BlazeEngine/UI/Core/Node.h"
#include <algorithm>
#include <limits>

namespace Blaze::UI
{
	namespace
	{
		constexpr float Unbounded = std::numeric_limits<float>::infinity();
	}

	GridLayout::GridLayout(Node& owner, const Properties& properties)
		: Layout(owner), columns(1), spacing(0.0f, 0.0f), cellSize(0.0f, 0.0f),
		horizontalAlignment(LayoutAlignment::Start), verticalAlignment(LayoutAlignment::Start)
	{
		if (properties.columns == 0)
			BLAZE_LOG_ERROR("A grid layout needs at least one column, got 0. Using 1 column");
		else
			columns = properties.columns;

		if (CheckSetting(properties.spacing.x, "horizontal spacing") && CheckSetting(properties.spacing.y, "vertical spacing"))
			spacing = properties.spacing;

		SetCellSize(properties.cellSize);
		SetAlignment(properties.horizontalAlignment, properties.verticalAlignment);
		SetSizing(properties.xSizing, properties.ySizing);
		SetPadding(properties.padding);
	}
	GridLayout::GridLayout(Node& owner, const Properties& properties, ArrayView<Node&> items)
		: GridLayout(owner, properties)
	{
		for (auto& item : items)
			AddItem(item);
	}
	GridLayout::~GridLayout()
	{
		for (auto& item : items)
			UnregisterItem(item);
	}
	void GridLayout::AddItem(Node& node)
	{
		if (!RegisterItem(node))
			return;

		items.AddBack(node);
	}
	void GridLayout::SetColumns(uint32 newColumns)
	{
		if (!CheckCanChange("set the column count"))
			return;

		if (newColumns == 0)
		{
			BLAZE_LOG_ERROR("A grid layout needs at least one column, got 0. The change is ignored");
			return;
		}

		if (columns == newColumns)
			return;

		columns = newColumns;
		MarkDirty();
	}
	void GridLayout::SetSpacing(Vec2f newSpacing)
	{
		if (!CheckCanChange("set the spacing") || !CheckSetting(newSpacing.x, "horizontal spacing") || !CheckSetting(newSpacing.y, "vertical spacing"))
			return;

		if (spacing == newSpacing)
			return;

		spacing = newSpacing;
		MarkDirty();
	}
	void GridLayout::SetCellSize(Vec2f newCellSize)
	{
		if (!CheckCanChange("set the cell size") || !CheckSetting(newCellSize.x, "cell width") || !CheckSetting(newCellSize.y, "cell height"))
			return;

		if (cellSize == newCellSize)
			return;

		cellSize = newCellSize;
		MarkDirty();
	}
	void GridLayout::SetAlignment(LayoutAlignment newHorizontalAlignment, LayoutAlignment newVerticalAlignment)
	{
		if (!CheckCanChange("set the alignment"))
			return;

		if (horizontalAlignment == newHorizontalAlignment && verticalAlignment == newVerticalAlignment)
			return;

		horizontalAlignment = newHorizontalAlignment;
		verticalAlignment = newVerticalAlignment;
		MarkDirty();
	}
	Vec2f GridLayout::MeasureContent(Vec2f /*available*/)
	{
		//The cells are sized by the items or by the cell size, the available space doesn't change them
		return MeasureCells();
	}
	void GridLayout::ArrangeContent(Vec2f origin, Vec2f /*size*/)
	{
		//The grid starts at the content box's top-left corner and may be smaller or larger than the box
		MeasureCells();

		Vec2f cellOrigin = origin;
		uintMem index = 0;

		for (auto& item : items)
		{
			if (!item.IsEnabled())
				continue;

			if (index == itemSizes.Count())
			{
				BLAZE_LOG_ERROR("An item of a grid layout was enabled while the layout was running. The item isn't placed this update");
				break;
			}

			const uintMem column = index % columns;
			const uintMem row = index / columns;
			const Vec2f cell = { columnWidths[column], rowHeights[row] };

			Vec2f offset;
			Vec2f itemSize = itemSizes[index];
			AlignInSpace(horizontalAlignment, cell.x, offset.x, itemSize.x);
			AlignInSpace(verticalAlignment, cell.y, offset.y, itemSize.y);

			PlaceItem(item, cellOrigin + offset, itemSize);

			cellOrigin.x += cell.x + spacing.x;

			if (column + 1 == columns)
			{
				cellOrigin.x = origin.x;
				cellOrigin.y += cell.y + spacing.y;
			}

			++index;
		}
	}
	void GridLayout::EraseItem(Node& node)
	{
		items.Erase(node);
	}
	Vec2f GridLayout::MeasureCells()
	{
		columnWidths.Clear();
		rowHeights.Clear();
		itemSizes.Clear();

		const Vec2f itemAvailable = {
			cellSize.x > 0.0f ? cellSize.x : Unbounded,
			cellSize.y > 0.0f ? cellSize.y : Unbounded
		};

		uintMem index = 0;

		for (auto& item : items)
		{
			if (!item.IsEnabled())
				continue;

			const uintMem column = index % columns;

			if (column == 0)
				rowHeights.AddBack(0.0f);
			if (column == columnWidths.Count())
				columnWidths.AddBack(0.0f);

			const Vec2f size = MeasureItem(item, itemAvailable);
			itemSizes.AddBack(size);
			columnWidths[column] = std::max(columnWidths[column], size.x);
			rowHeights.Last() = std::max(rowHeights.Last(), size.y);

			++index;
		}

		if (cellSize.x > 0.0f)
			for (auto& width : columnWidths)
				width = cellSize.x;

		if (cellSize.y > 0.0f)
			for (auto& height : rowHeights)
				height = cellSize.y;

		Vec2f total(0.0f, 0.0f);

		for (float width : columnWidths)
			total.x += width;
		for (float height : rowHeights)
			total.y += height;

		if (columnWidths.Count() > 1)
			total.x += spacing.x * static_cast<float>(columnWidths.Count() - 1);
		if (rowHeights.Count() > 1)
			total.y += spacing.y * static_cast<float>(rowHeights.Count() - 1);

		return total;
	}
}
