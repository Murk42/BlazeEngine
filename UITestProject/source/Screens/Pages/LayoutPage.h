#pragma once
#include "Screens/Pages/TestPage.h"

class LayoutPage : public TestPage
{
public:
	LayoutPage(UI::Node& parent, TestContext& context);
private:
	UI::Nodes::EmptyNode firstRow{ content, Size(0, 0) };

	//Cross alignment, one 90 px wide vertical stack per alignment
	TestSection alignmentSection{ firstRow, Vec2f(420, 200), u8"Stack cross alignment",
		u8"Four 90 px wide columns. In each the boxes are against the left edge (Start), centered (Center), against the right "
		u8"edge (End), or as wide as the column (Stretch). Every column has the same height, the boxes are 4 px apart." };
	UI::Nodes::EmptyNode startColumn{ alignmentSection.frame, Size(90, 0) };
	UI::Nodes::Label startLabel{ startColumn, UI::NodeTransform(), "default12", u8"Start" };
	UI::Nodes::Panel startBoxA{ startColumn, Size(30, 16), "test.box" };
	UI::Nodes::Panel startBoxB{ startColumn, Size(70, 16), "test.boxAlt" };
	UI::Nodes::Panel startBoxC{ startColumn, Size(50, 16), "test.boxGreen" };
	FitStack startColumnLayout{ startColumn, Vertical, 4.0f, { startLabel, startBoxA, startBoxB, startBoxC } };
	UI::Nodes::EmptyNode centerColumn{ alignmentSection.frame, Size(90, 0) };
	UI::Nodes::Label centerLabel{ centerColumn, UI::NodeTransform(), "default12", u8"Center" };
	UI::Nodes::Panel centerBoxA{ centerColumn, Size(30, 16), "test.box" };
	UI::Nodes::Panel centerBoxB{ centerColumn, Size(70, 16), "test.boxAlt" };
	UI::Nodes::Panel centerBoxC{ centerColumn, Size(50, 16), "test.boxGreen" };
	FitStack centerColumnLayout{ centerColumn, Vertical, 4.0f, { centerLabel, centerBoxA, centerBoxB, centerBoxC } };
	UI::Nodes::EmptyNode endColumn{ alignmentSection.frame, Size(90, 0) };
	UI::Nodes::Label endLabel{ endColumn, UI::NodeTransform(), "default12", u8"End" };
	UI::Nodes::Panel endBoxA{ endColumn, Size(30, 16), "test.box" };
	UI::Nodes::Panel endBoxB{ endColumn, Size(70, 16), "test.boxAlt" };
	UI::Nodes::Panel endBoxC{ endColumn, Size(50, 16), "test.boxGreen" };
	FitStack endColumnLayout{ endColumn, Vertical, 4.0f, { endLabel, endBoxA, endBoxB, endBoxC } };
	UI::Nodes::EmptyNode stretchColumn{ alignmentSection.frame, Size(90, 0) };
	UI::Nodes::Label stretchLabel{ stretchColumn, UI::NodeTransform(), "default12", u8"Stretch" };
	UI::Nodes::Panel stretchBoxA{ stretchColumn, Size(30, 16), "test.box" };
	UI::Nodes::Panel stretchBoxB{ stretchColumn, Size(70, 16), "test.boxAlt" };
	UI::Nodes::Panel stretchBoxC{ stretchColumn, Size(50, 16), "test.boxGreen" };
	FitStack stretchColumnLayout{ stretchColumn, Vertical, 4.0f, { stretchLabel, stretchBoxA, stretchBoxB, stretchBoxC } };
	UI::StackLayout alignmentFrameLayout{ alignmentSection.frame, { .direction = Horizontal, .spacing = 10.0f }, { { startColumn }, { centerColumn }, { endColumn }, { stretchColumn } } };

	//Weights, each row stretched to the frame's width
	TestSection weightSection{ firstRow, Vec2f(420, 200), u8"Stack weights",
		u8"Top row: the boxes fill the width 1 : 2 : 1, 6 px apart. Hiding the middle box splits the width 1 : 1 between the "
		u8"other two, with no gap left behind. Bottom row: 60 px boxes at both ends, the middle one fills the rest." };
	UI::Nodes::Label weightTopLabel{ weightSection.frame, UI::NodeTransform(), "default12", u8"weights 1 : 2 : 1" };
	UI::Nodes::EmptyNode weightTopRow{ weightSection.frame };
	UI::Nodes::Panel weightTopLeft{ weightTopRow, Size(0, 30), "test.box" };
	UI::Nodes::Panel weightTopMiddle{ weightTopRow, Size(0, 30), "test.boxAlt" };
	UI::Nodes::Panel weightTopRight{ weightTopRow, Size(0, 30), "test.boxGreen" };
	FitStack weightTopRowLayout{ weightTopRow, Horizontal, 6.0f, { weightTopLeft, weightTopMiddle, weightTopRight } };
	UI::Nodes::Label weightBottomLabel{ weightSection.frame, UI::NodeTransform(), "default12", u8"60 px, weight 1, 60 px" };
	UI::Nodes::EmptyNode weightBottomRow{ weightSection.frame };
	UI::Nodes::Panel weightBottomLeft{ weightBottomRow, Size(60, 30), "test.box" };
	UI::Nodes::Panel weightBottomMiddle{ weightBottomRow, Size(0, 30), "test.boxAlt" };
	UI::Nodes::Panel weightBottomRight{ weightBottomRow, Size(60, 30), "test.boxGreen" };
	FitStack weightBottomRowLayout{ weightBottomRow, Horizontal, 6.0f, { weightBottomLeft, weightBottomMiddle, weightBottomRight } };
	UI::StackLayout weightFrameLayout{ weightSection.frame, { .direction = Vertical, .spacing = 10.0f }, { { weightTopLabel }, { weightTopRow }, { weightBottomLabel }, { weightBottomRow } } };
	UI::Nodes::LabeledButton weightToggleButton{ weightSection.controls, Size(200, 30), "test.button", u8"Hide middle box" };
	FitStack weightControlsLayout{ weightSection.controls, Vertical, 6.0f, { weightToggleButton } };

	//Grid
	TestSection gridSection{ firstRow, Vec2f(420, 200), u8"Grid",
		u8"Six boxes in 3 columns, 8 px apart. With auto cells a column is as wide as its widest box and a row as tall as its "
		u8"tallest box. With fixed cells every cell is 80 x 60. The alignment buttons move the boxes inside their cells." };
	UI::Nodes::Panel gridBox0{ gridSection.frame, Size(30, 20), "test.box" };
	UI::Nodes::Panel gridBox1{ gridSection.frame, Size(60, 30), "test.boxAlt" };
	UI::Nodes::Panel gridBox2{ gridSection.frame, Size(40, 50), "test.boxGreen" };
	UI::Nodes::Panel gridBox3{ gridSection.frame, Size(20, 20), "test.boxAlt" };
	UI::Nodes::Panel gridBox4{ gridSection.frame, Size(50, 20), "test.boxGreen" };
	UI::Nodes::Panel gridBox5{ gridSection.frame, Size(30, 40), "test.box" };
	UI::GridLayout gridLayout{ gridSection.frame, { .columns = 3, .spacing = Vec2f(8, 8) }, { gridBox0, gridBox1, gridBox2, gridBox3, gridBox4, gridBox5 } };
	UI::Nodes::EmptyNode gridButtons{ gridSection.controls };
	UI::Nodes::LabeledButton gridHorizontalButton{ gridButtons, Size(130, 28), "test.button", u8"" };
	UI::Nodes::LabeledButton gridVerticalButton{ gridButtons, Size(130, 28), "test.button", u8"" };
	UI::Nodes::LabeledButton gridCellButton{ gridButtons, Size(130, 28), "test.button", u8"" };
	FitStack gridButtonsLayout{ gridButtons, Horizontal, 10.0f, { gridHorizontalButton, gridVerticalButton, gridCellButton } };
	FitStack gridControlsLayout{ gridSection.controls, Vertical, 6.0f, { gridButtons } };

	UI::Nodes::EmptyNode secondRow{ content, Size(0, 0) };

	//Collapse and fit to content. The blue panel isn't an item, its layout sizes it to its lines
	TestSection fitSection{ secondRow, Vec2f(420, 200), u8"Collapse & fit to content",
		u8"The blue panel is always just big enough for its lines plus 8 px padding. Hiding a line closes the gap and shrinks "
		u8"the panel, changing the first line's text widens or narrows it." };
	UI::Nodes::Panel fitPanel{ fitSection.frame, At(10, 10), "test.box" };
	UI::Nodes::Label fitLine1{ fitPanel, UI::NodeTransform(), "default16", u8"Line 1" };
	UI::Nodes::Label fitLine2{ fitPanel, UI::NodeTransform(), "default16", u8"Line 2" };
	UI::Nodes::Label fitLine3{ fitPanel, UI::NodeTransform(), "default16", u8"Line 3" };
	UI::Nodes::Label fitLine4{ fitPanel, UI::NodeTransform(), "default16", u8"Line 4" };
	FitStack fitPanelLayout{ fitPanel, Vertical, 6.0f, { fitLine1, fitLine2, fitLine3, fitLine4 } };
	UI::Nodes::EmptyNode fitButtons{ fitSection.controls, Size(0, 0) };
	UI::Nodes::LabeledButton fitToggleLine2Button{ fitButtons, Size(130, 28), "test.button", u8"Toggle line 2" };
	UI::Nodes::LabeledButton fitToggleLine4Button{ fitButtons, Size(130, 28), "test.button", u8"Toggle line 4" };
	UI::Nodes::LabeledButton fitTextButton{ fitButtons, Size(130, 28), "test.button", u8"Change line 1" };
	FitStack fitButtonsLayout{ fitButtons, Horizontal, 10.0f, { fitToggleLine2Button, fitToggleLine4Button, fitTextButton } };
	FitStack fitControlsLayout{ fitSection.controls, Vertical, 6.0f, { fitButtons } };

	//Sizes passed down. The blue panel's width is set by the slider, its height fits its content
	TestSection wrapSection{ secondRow, Vec2f(420, 200), u8"Wrapping in a weighted item",
		u8"The text sits between two green squares and wraps to the space between them. Narrowing the panel with the slider "
		u8"adds lines, and the panel grows taller to fit them; widening it removes lines." };
	UI::Nodes::Panel wrapPanel{ wrapSection.frame, At(10, 10, 300, 0), "test.box" };
	UI::Nodes::Panel wrapLeftBox{ wrapPanel, Size(30, 30), "test.boxGreen" };
	UI::Nodes::Label wrapText{ wrapPanel, UI::NodeTransform(), "default16",
		u8"This text is a weighted item, so it gets the width left between the squares and wraps to it." };
	UI::Nodes::Panel wrapRightBox{ wrapPanel, Size(30, 30), "test.boxGreen" };
	UI::StackLayout wrapPanelLayout{ wrapPanel, { .direction = Horizontal, .spacing = 8.0f }, { { wrapLeftBox }, { wrapText, 1 }, { wrapRightBox } } };
	ValueSlider wrapWidthSlider{ wrapSection.controls, Size(420, 24), u8"Width", 150, 400, 300, "{.0f} px", [this](float value) { SetWrapPanelWidth(value); } };
	FitStack wrapControlsLayout{ wrapSection.controls, Vertical, 6.0f, { wrapWidthSlider } };

	FitStack firstRowLayout{ firstRow, Horizontal, 30.0f, { alignmentSection, weightSection, gridSection } };
	FitStack secondRowLayout{ secondRow, Horizontal, 30.0f, { fitSection, wrapSection } };
	FitStack contentLayout{ content, Vertical, 30.0f, { firstRow, secondRow } };

	uint8 gridHorizontalAlignment = 0;
	uint8 gridVerticalAlignment = 0;
	bool gridFixedCells = false;
	bool fitLongText = false; 

	void UpdateGrid();
	void SetWrapPanelWidth(float width);
};
