#pragma once
#include "Screens/Pages/TestPage.h"

class ClippingPage : public TestPage
{
public:
	ClippingPage(UI::Node& parent, TestContext& context);
private:
	UI::Nodes::EmptyNode row{ content, Size(0, 0) };

	//Scroll view
	TestSection scrollSection{ row, Vec2f(300, 260), u8"Scroll view",
		u8"Items and their text are cut at the blue viewport edge. Hovering or clicking the hidden part of an item "
		u8"does nothing; the visible part works and reports in the status bar. With clipping off, items draw past the viewport." };
	UI::Nodes::Panel scrollViewport{ scrollSection.frame, Centered(260, 220), "test.clip" };
	//Not an item of a layout, the scroll slider moves it
	UI::Nodes::EmptyNode scrollContent{ scrollViewport, At(0, 0) };
	static constexpr uintMem ScrollItemCount = 8;
	UI::Nodes::LabeledButton scrollItems[ScrollItemCount]{
		{ scrollContent, Size(240, 40), "test.button", u8"Item 1" },
		{ scrollContent, Size(240, 40), "test.button", u8"Item 2" },
		{ scrollContent, Size(240, 40), "test.button", u8"Item 3" },
		{ scrollContent, Size(240, 40), "test.button", u8"Item 4" },
		{ scrollContent, Size(240, 40), "test.button", u8"Item 5" },
		{ scrollContent, Size(240, 40), "test.button", u8"Item 6" },
		{ scrollContent, Size(240, 40), "test.button", u8"Item 7" },
		{ scrollContent, Size(240, 40), "test.button", u8"Item 8" },
	};
	FitStack scrollContentLayout{ scrollContent, Vertical, 10.0f, {
		scrollItems[0], scrollItems[1], scrollItems[2], scrollItems[3], scrollItems[4], scrollItems[5], scrollItems[6], scrollItems[7] } };
	ValueSlider scrollSlider{ scrollSection.controls, Size(300, 24), u8"Scroll", 0, 190, 0, "{.0f} px", [this](float value) { SetNodePosition(scrollContent, { 0, value }); } };
	ValueSlider scrollScaleSlider{ scrollSection.controls, Size(300, 24), u8"Scale", 0.5f, 1.5f, 1.0f, "{.2f}x", [this](float value) { scrollViewport.SetScale(value); } };
	UI::Nodes::LabeledButton scrollClipToggle{ scrollSection.controls, Size(160, 30), "test.button", u8"Clipping: ON" };
	FitStack scrollControlsLayout{ scrollSection.controls, Vertical, 6.0f, { scrollSlider, scrollScaleSlider, scrollClipToggle } };

	//Nested clipping, placed manually because the viewport offsets are what's tested
	TestSection nestedSection{ row, Vec2f(300, 260), u8"Nested clipping",
		u8"The orange content is visible only where the orange inner viewport and the blue outer viewport overlap. "
		u8"Moving the inner viewport past the outer one cuts it, and its content, at the blue edge." };
	UI::Nodes::Panel outerClip{ nestedSection.frame, Centered(240, 200), "test.clip" };
	UI::Nodes::Panel innerClip{ outerClip, Centered(150, 110), "test.clipInner" };
	UI::Nodes::Panel innerContent{ innerClip, Centered(400, 60), "test.boxAlt" };
	UI::Nodes::Label innerContentLabel{ innerClip, Centered(0, 0, 0, -40), "default20", u8"INNER CONTENT TEXT" };
	ValueSlider innerXSlider{ nestedSection.controls, Size(300, 24), u8"Inner X", -150, 150, 0, "{.0f} px", [this](float) { MoveInnerClip(); } };
	ValueSlider innerYSlider{ nestedSection.controls, Size(300, 24), u8"Inner Y", -120, 120, 0, "{.0f} px", [this](float) { MoveInnerClip(); } };
	FitStack nestedControlsLayout{ nestedSection.controls, Vertical, 6.0f, { innerXSlider, innerYSlider } };

	//Rotated child
	TestSection rotatedChildSection{ row, Vec2f(280, 260), u8"Rotated child",
		u8"At 0, 90, 180 and 270 deg the orange bar is cut at the blue viewport edge. At any other angle the parent clip is "
		u8"dropped by design, and the whole bar is drawn." };
	UI::Nodes::Panel rotatedChildClip{ rotatedChildSection.frame, Centered(220, 160), "test.clip" };
	UI::Nodes::Panel rotatedChild{ rotatedChildClip, Centered(300, 50), "test.boxAlt" };
	UI::Nodes::Label rotatedChildLabel{ rotatedChild, Centered(0, 0), "default16", u8"rotated child" };
	ValueSlider rotatedChildSlider{ rotatedChildSection.controls, Size(280, 24), u8"Child rot", 0, 360, 0, "{.1f} deg", [this](float value) { RotateChild(value); } };
	UI::Nodes::EmptyNode snapButtons{ rotatedChildSection.controls, Size(0, 0) };
	UI::Nodes::LabeledButton snap0Button{ snapButtons, Size(62, 28), "test.button", u8"0" };
	UI::Nodes::LabeledButton snap45Button{ snapButtons, Size(62, 28), "test.button", u8"45" };
	UI::Nodes::LabeledButton snap90Button{ snapButtons, Size(62, 28), "test.button", u8"90" };
	UI::Nodes::LabeledButton snap180Button{ snapButtons, Size(62, 28), "test.button", u8"180" };
	FitStack snapButtonsLayout{ snapButtons, Horizontal, 10.0f, { snap0Button, snap45Button, snap90Button, snap180Button } };
	UI::Nodes::Label rotatedChildStateLabel{ rotatedChildSection.controls, UI::NodeTransform(), "default16", u8"" };
	FitStack rotatedChildControlsLayout{ rotatedChildSection.controls, Vertical, 6.0f, { rotatedChildSlider, snapButtons, rotatedChildStateLabel } };

	//Rotated clipping container
	TestSection rotatedContainerSection{ row, Vec2f(280, 260), u8"Rotated clip container",
		u8"The green panel is cut exactly along the rotated edges of the blue viewport at every angle, "
		u8"because the green panel isn't rotated relative to it." };
	UI::Nodes::Panel rotatedContainer{ rotatedContainerSection.frame, Centered(200, 120), "test.clip" };
	UI::Nodes::Panel rotatedContainerChild{ rotatedContainer, Centered(200, 80, 70, 30), "test.boxGreen" };
	UI::Nodes::Label rotatedContainerLabel{ rotatedContainerChild, Centered(0, 0), "default16", u8"clipped text" };
	ValueSlider rotatedContainerSlider{ rotatedContainerSection.controls, Size(280, 24), u8"View rot", 0, 360, 0, "{.0f} deg", [this](float value) { SetNodeRotation(rotatedContainer, value); } };
	FitStack rotatedContainerControlsLayout{ rotatedContainerSection.controls, Vertical, 6.0f, { rotatedContainerSlider } };

	FitStack rowLayout{ row, Horizontal, 30.0f, { scrollSection, nestedSection, rotatedChildSection, rotatedContainerSection } };
	FitStack contentLayout{ content, Vertical, 30.0f, { row } };

	void MoveInnerClip();
	void RotateChild(float degrees);
};
