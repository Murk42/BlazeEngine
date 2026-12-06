#include "pch.h"
#include "Screens/Pages/ClippingPage.h"

ClippingPage::ClippingPage(UI::Node& parent, TestContext& context)
	: TestPage(parent, context, u8"Clipping",
		u8"Tests the clip rect: viewports with the clip children flag set cut their subtree, both drawing and hit testing. "
		u8"Nested viewports intersect. Children rotated by a multiple of 90 deg relative to their parent keep the parent clip, "
		u8"other angles drop it. Nested screens can't be tested yet because a Screen can only be constructed as a root.")
{
	//Same placement as before the layout: items 10 in from the viewport's top-left, 10 apart
	scrollContentLayout.SetPadding({ .left = 10, .top = 10 });

	scrollViewport.SetClipChildrenFlag(true);
	outerClip.SetClipChildrenFlag(true);
	innerClip.SetClipChildrenFlag(true);
	rotatedChildClip.SetClipChildrenFlag(true);
	rotatedContainer.SetClipChildrenFlag(true);

	for (uintMem i = 0; i < ScrollItemCount; ++i)
		scrollItems[i].SetPressedCallback([this, i]()
			{
				this->context.setStatus(ToU8(Format("Clipping: pressed scroll item {}", i + 1)));
			});

	scrollClipToggle.SetPressedCallback([this]()
		{
			const bool clip = !scrollViewport.GetClipChildrenFlag();
			scrollViewport.SetClipChildrenFlag(clip);

			if (clip)
			{
				scrollClipToggle.SetText(u8"Clipping: ON");
				this->context.setStatus(u8"Clipping: scroll view clipping on");
			}
			else
			{
				scrollClipToggle.SetText(u8"Clipping: OFF");
				this->context.setStatus(u8"Clipping: scroll view clipping off");
			}
		});

	snap0Button.SetPressedCallback([this]() { rotatedChildSlider.SetValue(0); });
	snap45Button.SetPressedCallback([this]() { rotatedChildSlider.SetValue(45); });
	snap90Button.SetPressedCallback([this]() { rotatedChildSlider.SetValue(90); });
	snap180Button.SetPressedCallback([this]() { rotatedChildSlider.SetValue(180); });

	RotateChild(0);
}
void ClippingPage::MoveInnerClip()
{
	SetNodePosition(innerClip, { innerXSlider.GetValue(), innerYSlider.GetValue() });
}
void ClippingPage::RotateChild(float degrees)
{
	SetNodeRotation(rotatedChild, degrees);

	if (IsMultipleOf90Degrees(degrees))
		rotatedChildStateLabel.SetText(u8"Parent clip: applied");
	else
		rotatedChildStateLabel.SetText(u8"Parent clip: dropped (not a multiple of 90 deg)");
}
