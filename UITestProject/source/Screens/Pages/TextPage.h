#pragma once
#include "Screens/Pages/TestPage.h"

class TextPage : public TestPage
{
public:
	TextPage(UI::Node& parent, TestContext& context);
private:
	UI::Nodes::EmptyNode firstRow{ content, Size(0, 0) };

	//Sizes
	TestSection sizesSection{ firstRow, Vec2f(380, 220), u8"Font sizes",
		u8"Four lines of increasing size, each crisp and evenly spaced. The 32 px line is dark red (its style's color)." };
	UI::Nodes::Label size12Label{ sizesSection.frame, UI::NodeTransform(), "default12", u8"12 px - The quick brown fox jumps over the lazy dog" };
	UI::Nodes::Label size16Label{ sizesSection.frame, UI::NodeTransform(), "default16", u8"16 px - The quick brown fox jumps" };
	UI::Nodes::Label size20Label{ sizesSection.frame, UI::NodeTransform(), "default20", u8"20 px - The quick brown fox" };
	UI::Nodes::Label size32Label{ sizesSection.frame, UI::NodeTransform(), "default32", u8"32 px - Quick fox" };
	UI::StackLayout sizesFrameLayout{ sizesSection.frame, { .direction = Vertical, .spacing = 12.0f }, { { size12Label }, { size16Label }, { size20Label }, { size32Label } } };

	//Colors & Unicode
	TestSection unicodeSection{ firstRow, Vec2f(400, 220), u8"Colors & Unicode",
		u8"Green, orange and grey lines in their colors. The Cyrillic and accented Latin lines render every character, "
		u8"with no boxes or gaps." };
	UI::Nodes::Label goodColorLabel{ unicodeSection.frame, UI::NodeTransform(), "default16Good", u8"Green text style" };
	UI::Nodes::Label warnColorLabel{ unicodeSection.frame, UI::NodeTransform(), "default16Warn", u8"Orange text style" };
	UI::Nodes::Label dimColorLabel{ unicodeSection.frame, UI::NodeTransform(), "default14Dim", u8"Grey 14 px text style" };
	UI::Nodes::Label cyrillicLabel{ unicodeSection.frame, UI::NodeTransform(), "default16", u8"Ћирилица: Брза смеђа лисица скаче" };
	UI::Nodes::Label cyrillicLabel2{ unicodeSection.frame, UI::NodeTransform(), "default16", u8"ЉЊЏ љњџ ЂЋ ђћ Шш Жж Чч" };
	UI::Nodes::Label latinLabel{ unicodeSection.frame, UI::NodeTransform(), "default16", u8"Latinica: Čč Ćć Đđ Šš Žž ÀÉÎÕÜ ñ ß" };
	UI::StackLayout unicodeFrameLayout{ unicodeSection.frame, { .direction = Vertical, .spacing = 8.0f }, { { goodColorLabel }, { warnColorLabel }, { dimColorLabel }, { cyrillicLabel }, { cyrillicLabel2 }, { latinLabel } } };

	//Wrapping, placed manually because the guide's position follows the wrap width
	TestSection wrapSection{ firstRow, Vec2f(420, 260), u8"Wrapping",
		u8"Lines break between words so that no line crosses the blue guide. Explicit line breaks always start a new line, "
		u8"and the empty line between paragraphs is kept." };
	UI::Nodes::Label wrapLabel{ wrapSection.frame, At(10, 10), "default16",
		u8"This paragraph is long enough that it has to wrap several times as the wrap width shrinks.\n"
		u8"\n"
		u8"Second paragraph, after an empty line. Веома дугачка реч: неуобичајенооооооо." };
	UI::Nodes::Panel wrapGuide{ wrapSection.frame, At(10, 0, 2, 260), "test.line" };
	ValueSlider wrapWidthSlider{ wrapSection.controls, Size(420, 24), u8"Wrap width", 150, 400, 300, "{.0f} px", [this](float value) { SetWrapWidth(value); } };
	FitStack wrapControlsLayout{ wrapSection.controls, Vertical, 6.0f, { wrapWidthSlider } };

	UI::Nodes::EmptyNode secondRow{ content, Size(0, 0) };

	//Transformed text, placed manually because rotating and scaling around the center is what's tested
	TestSection transformedSection{ secondRow, Vec2f(600, 220), u8"Rotated & scaled text",
		u8"The rotated label turns as one unit around its center, with the glyphs keeping their spacing. "
		u8"The scaled label grows and shrinks around its center and stays crisp." };
	UI::Nodes::Label rotatedLabel{ transformedSection.frame, Centered(0, 0, -150, 0), "default20", u8"Rotated label" };
	UI::Nodes::Label scaledLabel{ transformedSection.frame, Centered(0, 0, 150, 0), "default16", u8"Scaled label" };
	ValueSlider textRotationSlider{ transformedSection.controls, Size(600, 24), u8"Rotation", 0, 360, 0, "{.0f} deg", [this](float value) { SetNodeRotation(rotatedLabel, value); } };
	ValueSlider textScaleSlider{ transformedSection.controls, Size(600, 24), u8"Scale", 0.5f, 3.0f, 1.0f, "{.2f}x", [this](float value) { scaledLabel.SetScale(value); } };
	FitStack transformedControlsLayout{ transformedSection.controls, Vertical, 6.0f, { textRotationSlider, textScaleSlider } };

	FitStack firstRowLayout{ firstRow, Horizontal, 30.0f, { sizesSection, unicodeSection, wrapSection } };
	FitStack secondRowLayout{ secondRow, Horizontal, 30.0f, { transformedSection } };
	FitStack contentLayout{ content, Vertical, 30.0f, { firstRow, secondRow } };

	void SetWrapWidth(float width);
};
