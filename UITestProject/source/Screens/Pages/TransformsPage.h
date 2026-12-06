#pragma once
#include "Screens/Pages/TestPage.h"

class TransformsPage : public TestPage
{
public:
	TransformsPage(UI::Node& parent, TestContext& context);
private:
	static UI::NodeTransform PivotTransform(float x, float y);

	UI::Nodes::EmptyNode row{ content, Size(0, 0) };

	//Pivots and parent pivots, placed manually because the pivots are what's tested
	TestSection pivotSection{ row, Vec2f(300, 260), u8"Pivots & parent pivots",
		u8"Nine blue boxes sit exactly in the corners, edge centers and center of the frame. "
		u8"The orange box sits outside the top-right corner, touching it." };
	UI::Nodes::Panel pivot00{ pivotSection.frame, PivotTransform(0.0f, 0.0f), "test.box" };
	UI::Nodes::Panel pivot05{ pivotSection.frame, PivotTransform(0.0f, 0.5f), "test.box" };
	UI::Nodes::Panel pivot01{ pivotSection.frame, PivotTransform(0.0f, 1.0f), "test.box" };
	UI::Nodes::Panel pivot50{ pivotSection.frame, PivotTransform(0.5f, 0.0f), "test.box" };
	UI::Nodes::Panel pivot55{ pivotSection.frame, PivotTransform(0.5f, 0.5f), "test.box" };
	UI::Nodes::Panel pivot51{ pivotSection.frame, PivotTransform(0.5f, 1.0f), "test.box" };
	UI::Nodes::Panel pivot10{ pivotSection.frame, PivotTransform(1.0f, 0.0f), "test.box" };
	UI::Nodes::Panel pivot15{ pivotSection.frame, PivotTransform(1.0f, 0.5f), "test.box" };
	UI::Nodes::Panel pivot11{ pivotSection.frame, PivotTransform(1.0f, 1.0f), "test.box" };
	UI::Nodes::Panel pivotOutside{ pivotSection.frame, { .position = { 0, 0 }, .parentPivot = { 1, 1 }, .pivot = { 0, 0 }, .size = { 30, 30 } }, "test.boxAlt" };

	//Nested transforms, placed manually because the attachment to the parent's corners is what's tested
	TestSection nestedSection{ row, Vec2f(420, 260), u8"Nested rotation & scale",
		u8"The orange child stays attached to the top-right corner of the blue parent, and the green grandchild to the right edge "
		u8"of the orange child, for any rotation. Scaling the parent scales the whole subtree, including the label." };
	UI::Nodes::Panel nestedParent{ nestedSection.frame, Centered(140, 90), "test.box" };
	UI::Nodes::Label nestedParentLabel{ nestedParent, Centered(0, 0), "default16", u8"parent" };
	UI::Nodes::Panel nestedChild{ nestedParent, { .position = { 0, 0 }, .parentPivot = { 1, 1 }, .pivot = { 0, 0 }, .size = { 60, 40 } }, "test.boxAlt" };
	UI::Nodes::Panel nestedGrandchild{ nestedChild, { .position = { 0, 0 }, .parentPivot = { 1, 0.5f }, .pivot = { 0, 0.5f }, .size = { 30, 20 } }, "test.boxGreen" };
	ValueSlider parentRotationSlider{ nestedSection.controls, Size(420, 24), u8"Parent rot", 0, 360, 0, "{.0f} deg", [this](float value) { SetNodeRotation(nestedParent, value); } };
	ValueSlider childRotationSlider{ nestedSection.controls, Size(420, 24), u8"Child rot", 0, 360, 0, "{.0f} deg", [this](float value) { SetNodeRotation(nestedChild, value); } };
	ValueSlider parentScaleSlider{ nestedSection.controls, Size(420, 24), u8"Parent scale", 0.25f, 2.0f, 1.0f, "{.2f}x", [this](float value) { nestedParent.SetScale(value); } };
	UI::Nodes::LabeledButton nestedResetButton{ nestedSection.controls, Size(120, 30), "test.button", u8"Reset" };
	FitStack nestedControlsLayout{ nestedSection.controls, Vertical, 6.0f, { parentRotationSlider, childRotationSlider, parentScaleSlider, nestedResetButton } };

	//Enable / disable propagation, placed manually so that hiding a child doesn't move the other one
	TestSection enableSection{ row, Vec2f(360, 260), u8"Enable / disable propagation",
		u8"Disabling the blue parent hides both children. Disabling the orange child hides only it. "
		u8"The orange child stays hidden after re-enabling the parent if its own flag is off." };
	UI::Nodes::Panel enableParent{ enableSection.frame, Centered(220, 120), "test.box" };
	UI::Nodes::Panel enableChildA{ enableParent, Centered(70, 70, -50, 0), "test.boxAlt" };
	UI::Nodes::Panel enableChildB{ enableParent, Centered(70, 70, 50, 0), "test.boxGreen" };
	UI::Nodes::EmptyNode toggleButtons{ enableSection.controls, Size(0, 0) };
	UI::Nodes::LabeledButton toggleParentButton{ toggleButtons, Size(175, 30), "test.button", u8"Toggle parent" };
	UI::Nodes::LabeledButton toggleChildButton{ toggleButtons, Size(175, 30), "test.button", u8"Toggle orange child" };
	FitStack toggleButtonsLayout{ toggleButtons, Horizontal, 10.0f, { toggleParentButton, toggleChildButton } };
	UI::Nodes::Label enableStateLabel{ enableSection.controls, UI::NodeTransform(), "default16", u8"" };
	FitStack enableControlsLayout{ enableSection.controls, Vertical, 6.0f, { toggleButtons, enableStateLabel } };

	FitStack rowLayout{ row, Horizontal, 30.0f, { pivotSection, nestedSection, enableSection } };
	FitStack contentLayout{ content, Vertical, 30.0f, { row } };

	void UpdateEnableStateLabel();
};
