#include "pch.h"
#include "Screens/Pages/LayoutPage.h"

static StringView AlignmentName(UI::LayoutAlignment alignment)
{
	switch (alignment)
	{
	case UI::LayoutAlignment::Start: return "Start";
	case UI::LayoutAlignment::Center: return "Center";
	case UI::LayoutAlignment::End: return "End";
	case UI::LayoutAlignment::Stretch: return "Stretch";
	}
	return "";
}

LayoutPage::LayoutPage(UI::Node& parent, TestContext& context)
	: TestPage(parent, context, u8"Layout",
		u8"Tests the layouts: stack cross alignment and weights, grids with auto and fixed cells, disabled items collapsing, "
		u8"nodes fitted to their content, and sizes passed down to items (text wrapping to the space it's given).")
{
	alignmentFrameLayout.SetPadding({ .left = 10, .top = 10, .right = 10, .bottom = 10 });
	//The columns keep their 90 px width, so the alignments have room to differ
	startColumnLayout.SetSizing(UI::LayoutSizing::Fixed, UI::LayoutSizing::FitContent);
	centerColumnLayout.SetSizing(UI::LayoutSizing::Fixed, UI::LayoutSizing::FitContent);
	centerColumnLayout.SetCrossAlignment(UI::LayoutAlignment::Center);
	endColumnLayout.SetSizing(UI::LayoutSizing::Fixed, UI::LayoutSizing::FitContent);
	endColumnLayout.SetCrossAlignment(UI::LayoutAlignment::End);
	stretchColumnLayout.SetSizing(UI::LayoutSizing::Fixed, UI::LayoutSizing::FitContent);
	stretchColumnLayout.SetCrossAlignment(UI::LayoutAlignment::Stretch);

	weightFrameLayout.SetPadding({ .left = 10, .top = 10, .right = 10, .bottom = 10 });
	weightFrameLayout.SetCrossAlignment(UI::LayoutAlignment::Stretch);
	weightTopRowLayout.SetItemWeight(weightTopLeft, 1);
	weightTopRowLayout.SetItemWeight(weightTopMiddle, 2);
	weightTopRowLayout.SetItemWeight(weightTopRight, 1);
	weightBottomRowLayout.SetItemWeight(weightBottomMiddle, 1);
	weightToggleButton.SetPressedCallback([this]()
		{
			const bool hide = weightTopMiddle.GetNodeEnabledFlag();
			weightTopMiddle.SetEnabledFlag(!hide);

			if (hide)
			{
				weightToggleButton.SetText(u8"Show middle box");
				this->context.setStatus(u8"Layout: weighted middle box hidden");
			}
			else
			{
				weightToggleButton.SetText(u8"Hide middle box");
				this->context.setStatus(u8"Layout: weighted middle box shown");
			}
		});

	gridLayout.SetPadding({ .left = 10, .top = 10, .right = 10, .bottom = 10 });
	gridHorizontalButton.SetPressedCallback([this]()
		{
			gridHorizontalAlignment = (gridHorizontalAlignment + 1) % 4;
			UpdateGrid();
			this->context.setStatus(u8"Layout: grid horizontal alignment changed");
		});
	gridVerticalButton.SetPressedCallback([this]()
		{
			gridVerticalAlignment = (gridVerticalAlignment + 1) % 4;
			UpdateGrid();
			this->context.setStatus(u8"Layout: grid vertical alignment changed");
		});
	gridCellButton.SetPressedCallback([this]()
		{
			gridFixedCells = !gridFixedCells;
			UpdateGrid();
			this->context.setStatus(u8"Layout: grid cell size changed");
		});
	UpdateGrid();

	fitPanelLayout.SetPadding({ .left = 8, .top = 8, .right = 8, .bottom = 8 });
	fitToggleLine2Button.SetPressedCallback([this]() { fitLine2.SetEnabledFlag(!fitLine2.GetNodeEnabledFlag()); this->context.setStatus(u8"Layout: toggled line 2"); });
	fitToggleLine4Button.SetPressedCallback([this]() { fitLine4.SetEnabledFlag(!fitLine4.GetNodeEnabledFlag()); this->context.setStatus(u8"Layout: toggled line 4"); });
	fitTextButton.SetPressedCallback([this]()
		{
			fitLongText = !fitLongText;

			if (fitLongText)
				fitLine1.SetText(u8"Line 1, now with a much longer text");
			else
				fitLine1.SetText(u8"Line 1");

			this->context.setStatus(u8"Layout: changed line 1 text");
		});

	wrapPanelLayout.SetSizing(UI::LayoutSizing::Fixed, UI::LayoutSizing::FitContent);
	wrapPanelLayout.SetPadding({ .left = 8, .top = 8, .right = 8, .bottom = 8 });
}
void LayoutPage::UpdateGrid()
{
	const auto horizontal = static_cast<UI::LayoutAlignment>(gridHorizontalAlignment);
	const auto vertical = static_cast<UI::LayoutAlignment>(gridVerticalAlignment);

	gridLayout.SetAlignment(horizontal, vertical);
	gridLayout.SetCellSize(gridFixedCells ? Vec2f(80, 60) : Vec2f(0, 0));

	gridHorizontalButton.SetText(ToU8(Format("H: {}", AlignmentName(horizontal))));
	gridVerticalButton.SetText(ToU8(Format("V: {}", AlignmentName(vertical))));
	if (gridFixedCells)
		gridCellButton.SetText(u8"Cells: 80 x 60");
	else
		gridCellButton.SetText(u8"Cells: auto");
}
void LayoutPage::SetWrapPanelWidth(float width)
{
	UI::NodeTransform transform = wrapPanel.GetTransform();
	transform.size.x = width;
	wrapPanel.SetTransform(transform);
}
