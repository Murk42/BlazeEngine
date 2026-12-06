#pragma once
#include "Screens/Pages/TestPage.h"

class InputPage : public TestPage
{
public:
	InputPage(UI::Node& parent, TestContext& context);
private:
	UI::Nodes::EmptyNode firstRow{ content, Size(0, 0) };

	//Buttons
	TestSection buttonSection{ firstRow, Vec2f(340, 200), u8"Buttons",
		u8"Both buttons lighten on hover and darken while held. The counter increases only when the mouse is released "
		u8"over the button; dragging off before releasing doesn't count." };
	UI::Nodes::EmptyNode panelButtonRow{ buttonSection.frame };
	UI::Nodes::PanelButton panelButton{ panelButtonRow, Size(60, 60), "test.panelButton" };
	UI::Nodes::Label panelButtonCountLabel{ panelButtonRow, UI::NodeTransform(), "default16", u8"Pressed 0 times" };
	FitStack panelButtonRowLayout{ panelButtonRow, Horizontal, 20.0f, { panelButton, panelButtonCountLabel } };
	UI::Nodes::EmptyNode labeledButtonRow{ buttonSection.frame };
	UI::Nodes::LabeledButton labeledButton{ labeledButtonRow, Size(180, 40), "test.button", u8"Labeled button" };
	UI::Nodes::Label labeledButtonCountLabel{ labeledButtonRow, UI::NodeTransform(), "default16", u8"Pressed 0 times" };
	FitStack labeledButtonRowLayout{ labeledButtonRow, Horizontal, 20.0f, { labeledButton, labeledButtonCountLabel } };
	UI::StackLayout buttonFrameLayout{ buttonSection.frame, { .direction = Vertical, .spacing = 40.0f }, { { panelButtonRow }, { labeledButtonRow } } };

	//Slider
	TestSection sliderSection{ firstRow, Vec2f(360, 200), u8"Slider",
		u8"Dragging the handle moves it along the track and updates the value. The buttons jump the handle to 0, 0.5 and 1." };
	UI::Nodes::Slider slider{ sliderSection.frame, Size(320, 20) };
	UI::Nodes::Label sliderValueLabel{ sliderSection.frame, UI::NodeTransform(), "default16", u8"Value: 0.00" };
	UI::Nodes::EmptyNode sliderButtons{ sliderSection.frame };
	UI::Nodes::LabeledButton sliderSet0Button{ sliderButtons, Size(90, 30), "test.button", u8"Set 0" };
	UI::Nodes::LabeledButton sliderSetHalfButton{ sliderButtons, Size(90, 30), "test.button", u8"Set 0.5" };
	UI::Nodes::LabeledButton sliderSet1Button{ sliderButtons, Size(90, 30), "test.button", u8"Set 1" };
	FitStack sliderButtonsLayout{ sliderButtons, Horizontal, 10.0f, { sliderSet0Button, sliderSetHalfButton, sliderSet1Button } };
	UI::StackLayout sliderFrameLayout{ sliderSection.frame, { .direction = Vertical, .spacing = 20.0f }, { { slider }, { sliderValueLabel }, { sliderButtons } } };

	//Text inputs
	TestSection textInputSection{ firstRow, Vec2f(420, 200), u8"Text inputs",
		u8"Clicking a field shows a cursor. Typed text appears in it, and pressing Enter reports it below and in the status bar. "
		u8"The float field only reports values that parse as numbers." };
	//Names in the first column, fields in the second, so the fields line up whatever the name widths
	UI::Nodes::EmptyNode textInputGrid{ textInputSection.frame };
	UI::Nodes::Label textInputNameLabel{ textInputGrid, UI::NodeTransform(), "default16", u8"Text" };
	UI::Nodes::TextInput textInput{ textInputGrid, Size(300, 24), u8"", "default20", u8"Type and press Enter", "default14Dim" };
	UI::Nodes::Label floatInputNameLabel{ textInputGrid, UI::NodeTransform(), "default16", u8"Float" };
	UI::Nodes::FloatInput floatInput{ textInputGrid, Size(150, 24), 1.5f, "default20" };
	UI::GridLayout textInputGridLayout{ textInputGrid, { .columns = 2, .spacing = Vec2f(16, 16) }, { textInputNameLabel, textInput, floatInputNameLabel, floatInput } };
	UI::Nodes::Label textEnteredLabel{ textInputSection.frame, UI::NodeTransform(), "default16", u8"Entered: (nothing yet)" };
	UI::Nodes::Label floatEnteredLabel{ textInputSection.frame, UI::NodeTransform(), "default16", u8"Entered value: (nothing yet)" };
	UI::StackLayout textInputFrameLayout{ textInputSection.frame, { .direction = Vertical, .spacing = 14.0f }, { { textInputGrid }, { textEnteredLabel }, { floatEnteredLabel } } };

	UI::Nodes::EmptyNode secondRow{ content, Size(0, 0) };

	//Hit blocking, placed manually because the overlaps are what's tested
	TestSection blockingSection{ secondRow, Vec2f(760, 200), u8"Hit blocking",
		u8"Left: while the red overlay blocks hits, the part of the button under it doesn't react; when it doesn't block, the "
		u8"whole button reacts. Right: the button under the non-blocking label reacts through the label, the one under the "
		u8"blocking label doesn't react where the label covers it." };
	UI::Nodes::LabeledButton overlayTargetButton{ blockingSection.frame, At(20, 30, 240, 60), "test.button", u8"Button under overlay" };
	UI::Nodes::Panel overlay{ blockingSection.frame, At(150, 10, 160, 100), "test.overlay" };
	UI::Nodes::LabeledButton overlayToggleButton{ blockingSection.frame, At(20, 140, 240, 30), "test.button", u8"Overlay blocks hits: ON" };
	UI::Nodes::PanelButton nonBlockingTargetButton{ blockingSection.frame, At(400, 30, 160, 60), "test.panelButton" };
	UI::Nodes::Label nonBlockingLabel{ blockingSection.frame, At(410, 50), "default16Good", u8"Non-blocking label" };
	UI::Nodes::PanelButton blockingTargetButton{ blockingSection.frame, At(580, 30, 160, 60), "test.panelButton" };
	UI::Nodes::Label blockingLabel{ blockingSection.frame, At(595, 50), "default16Warn", u8"Blocking label" };

	FitStack firstRowLayout{ firstRow, Horizontal, 30.0f, { buttonSection, sliderSection, textInputSection } };
	FitStack secondRowLayout{ secondRow, Horizontal, 30.0f, { blockingSection } };
	FitStack contentLayout{ content, Vertical, 30.0f, { firstRow, secondRow } };

	uint32 panelButtonPressCount = 0;
	uint32 labeledButtonPressCount = 0;
};
