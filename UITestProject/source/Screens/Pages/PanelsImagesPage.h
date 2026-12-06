#pragma once
#include "Screens/Pages/TestPage.h"

class PanelsImagesPage : public TestPage
{
public:
	PanelsImagesPage(UI::Node& parent, TestContext& context);
private:
	static UI::ImageStyle MakeImageStyle(Graphics::Texture2D& texture, UI::ImageLayout layout);

	UI::Nodes::EmptyNode firstRow{ content, Size(0, 0) };

	//Corner radius, the boxes in the first row of the grid and their names under them
	TestSection cornerSection{ firstRow, Vec2f(440, 150), u8"Corner radius",
		u8"Radius 0, 5, 15 and 40. Corners get rounder from left to right with smooth, anti-aliased edges. "
		u8"Radius 40 on an 80 px box is a circle." };
	UI::Nodes::Panel corner0{ cornerSection.frame, Size(80, 80), "test.r0" };
	UI::Nodes::Panel corner5{ cornerSection.frame, Size(80, 80), "test.r5" };
	UI::Nodes::Panel corner15{ cornerSection.frame, Size(80, 80), "test.r15" };
	UI::Nodes::Panel corner40{ cornerSection.frame, Size(80, 80), "test.r40" };
	UI::Nodes::Label corner0Label{ cornerSection.frame, UI::NodeTransform(), "default12", u8"r = 0" };
	UI::Nodes::Label corner5Label{ cornerSection.frame, UI::NodeTransform(), "default12", u8"r = 5" };
	UI::Nodes::Label corner15Label{ cornerSection.frame, UI::NodeTransform(), "default12", u8"r = 15" };
	UI::Nodes::Label corner40Label{ cornerSection.frame, UI::NodeTransform(), "default12", u8"r = 40" };
	UI::GridLayout cornerGrid{ cornerSection.frame, { .columns = 4, .spacing = Vec2f(25, 10) }, {
		corner0, corner5, corner15, corner40,
		corner0Label, corner5Label, corner15Label, corner40Label } };

	//Border thickness
	TestSection borderSection{ firstRow, Vec2f(440, 150), u8"Border thickness",
		u8"Border 0, 1, 3 and 8. The light border gets thicker from left to right, follows the rounded corners, "
		u8"and is drawn inside the box (box sizes don't change)." };
	UI::Nodes::Panel border0{ borderSection.frame, Size(80, 80), "test.b0" };
	UI::Nodes::Panel border1{ borderSection.frame, Size(80, 80), "test.b1" };
	UI::Nodes::Panel border3{ borderSection.frame, Size(80, 80), "test.b3" };
	UI::Nodes::Panel border8{ borderSection.frame, Size(80, 80), "test.b8" };
	UI::Nodes::Label border0Label{ borderSection.frame, UI::NodeTransform(), "default12", u8"border = 0" };
	UI::Nodes::Label border1Label{ borderSection.frame, UI::NodeTransform(), "default12", u8"border = 1" };
	UI::Nodes::Label border3Label{ borderSection.frame, UI::NodeTransform(), "default12", u8"border = 3" };
	UI::Nodes::Label border8Label{ borderSection.frame, UI::NodeTransform(), "default12", u8"border = 8" };
	UI::GridLayout borderGrid{ borderSection.frame, { .columns = 4, .spacing = Vec2f(25, 10) }, {
		border0, border1, border3, border8,
		border0Label, border1Label, border3Label, border8Label } };

	//Translucency and draw order, placed manually because the overlaps are what's tested
	TestSection orderSection{ firstRow, Vec2f(320, 150), u8"Translucency & draw order",
		u8"Later siblings draw over earlier ones: orange over blue, green over both. "
		u8"Overlapping areas mix the colors because the panels are translucent." };
	UI::Nodes::Panel orderFirst{ orderSection.frame, At(30, 20, 120, 80), "test.translucentBlue" };
	UI::Nodes::Panel orderSecond{ orderSection.frame, At(100, 45, 120, 80), "test.translucentOrange" };
	UI::Nodes::Panel orderThird{ orderSection.frame, At(170, 25, 120, 80), "test.translucentGreen" };

	UI::Nodes::EmptyNode secondRow{ content, Size(0, 0) };

	//Image layouts, the frames in the first row of the grid and their names under them
	TestSection imageSection{ secondRow, Vec2f(720, 170), u8"Image layouts",
		u8"Each black frame is 110 x 110 and the image keeps its proportions except in Stretch. Fit: whole image inside the frame, "
		u8"letterboxed. Stretch: fills the frame, distorted. Fill: covers the frame, cropped, nothing outside. KeepWidth: frame "
		u8"width, may extend above/below. KeepHeight: frame height, may extend left/right." };
	UI::Nodes::Panel fitFrame{ imageSection.frame, Size(110, 110), "test.imageFrame" };
	UI::Nodes::Image fitImage{ fitFrame, Centered(110, 110), MakeImageStyle(context.texture, UI::ImageLayout::Fit) };
	UI::Nodes::Panel stretchFrame{ imageSection.frame, Size(110, 110), "test.imageFrame" };
	UI::Nodes::Image stretchImage{ stretchFrame, Centered(110, 110), MakeImageStyle(context.texture, UI::ImageLayout::Stretch) };
	UI::Nodes::Panel fillFrame{ imageSection.frame, Size(110, 110), "test.imageFrame" };
	UI::Nodes::Image fillImage{ fillFrame, Centered(110, 110), MakeImageStyle(context.texture, UI::ImageLayout::Fill) };
	UI::Nodes::Panel keepWidthFrame{ imageSection.frame, Size(110, 110), "test.imageFrame" };
	UI::Nodes::Image keepWidthImage{ keepWidthFrame, Centered(110, 110), MakeImageStyle(context.texture, UI::ImageLayout::KeepWidth) };
	UI::Nodes::Panel keepHeightFrame{ imageSection.frame, Size(110, 110), "test.imageFrame" };
	UI::Nodes::Image keepHeightImage{ keepHeightFrame, Centered(110, 110), MakeImageStyle(context.texture, UI::ImageLayout::KeepHeight) };
	UI::Nodes::Label fitLabel{ imageSection.frame, UI::NodeTransform(), "default12", u8"Fit" };
	UI::Nodes::Label stretchLabel{ imageSection.frame, UI::NodeTransform(), "default12", u8"Stretch" };
	UI::Nodes::Label fillLabel{ imageSection.frame, UI::NodeTransform(), "default12", u8"Fill" };
	UI::Nodes::Label keepWidthLabel{ imageSection.frame, UI::NodeTransform(), "default12", u8"KeepWidth" };
	UI::Nodes::Label keepHeightLabel{ imageSection.frame, UI::NodeTransform(), "default12", u8"KeepHeight" };
	UI::GridLayout imageGrid{ imageSection.frame, { .columns = 5, .spacing = Vec2f(30, 10) }, {
		fitFrame, stretchFrame, fillFrame, keepWidthFrame, keepHeightFrame,
		fitLabel, stretchLabel, fillLabel, keepWidthLabel, keepHeightLabel } };

	//Image blending
	TestSection blendSection{ secondRow, Vec2f(510, 170), u8"Image color blending",
		u8"Blend factor 0 shows the original image. Increasing it tints the image toward red, and at 1 the image is solid red." };
	UI::Nodes::Image blendImage{ blendSection.frame, Size(200, 130), MakeImageStyle(context.texture, UI::ImageLayout::Fit) };
	ValueSlider blendSlider{ blendSection.frame, Size(250, 24), u8"Blend", 0, 1, 0, "{.2f}", [this](float value) { SetBlendFactor(value); } };
	UI::StackLayout blendFrameLayout{ blendSection.frame, { .direction = Horizontal, .spacing = 20.0f }, { { blendImage }, { blendSlider } } };

	UI::Nodes::EmptyNode thirdRow{ content, Size(0, 0) };

	//Rotated panel, placed manually because rotating around the center is what's tested
	TestSection rotatedSection{ thirdRow, Vec2f(720, 200), u8"Rotated panel",
		u8"The rounded, bordered panel rotates around its center. Corners, border and anti-aliasing look the same at every angle, "
		u8"and the label inside rotates with it." };
	UI::Nodes::Panel rotatedPanel{ rotatedSection.frame, Centered(220, 90), "test.b3" };
	UI::Nodes::Label rotatedPanelLabel{ rotatedPanel, Centered(0, 0), "default16", u8"Rotated panel" };
	ValueSlider rotatedPanelSlider{ rotatedSection.controls, Size(720, 24), u8"Rotation", 0, 360, 0, "{.0f} deg", [this](float value) { SetNodeRotation(rotatedPanel, value); } };
	FitStack rotatedControlsLayout{ rotatedSection.controls, Vertical, 6.0f, { rotatedPanelSlider } };

	FitStack firstRowLayout{ firstRow, Horizontal, 30.0f, { cornerSection, borderSection, orderSection } };
	FitStack secondRowLayout{ secondRow, Horizontal, 30.0f, { imageSection, blendSection } };
	FitStack thirdRowLayout{ thirdRow, Horizontal, 30.0f, { rotatedSection } };
	FitStack contentLayout{ content, Vertical, 30.0f, { firstRow, secondRow, thirdRow } };

	void SetBlendFactor(float blendFactor);
};
