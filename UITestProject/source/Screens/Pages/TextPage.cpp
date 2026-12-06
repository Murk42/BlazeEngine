#include "pch.h"
#include "Screens/Pages/TextPage.h"

TextPage::TextPage(UI::Node& parent, TestContext& context)
	: TestPage(parent, context, u8"Text",
		u8"Tests text rendering: sizes, colors, non-ASCII characters, wrapping at a given width, and text under rotation and scale.")
{
	sizesFrameLayout.SetPadding({ .left = 15, .top = 15, .right = 15, .bottom = 15 });
	unicodeFrameLayout.SetPadding({ .left = 15, .top = 15, .right = 15, .bottom = 15 });

	SetWrapWidth(wrapWidthSlider.GetValue());
}
void TextPage::SetWrapWidth(float width)
{
	wrapLabel.SetWrapWidth(width);
	SetNodePosition(wrapGuide, { 10 + width, 0 });
}
