#include "pch.h"
#include "Screens/Pages/TransformsPage.h"

TransformsPage::TransformsPage(UI::Node& parent, TestContext& context)
	: TestPage(parent, context, u8"Transforms & layout",
		u8"Tests node positioning with pivots and parent pivots, how rotation and scale propagate through nested nodes, "
		u8"and how the enabled state propagates to children.")
{
	nestedResetButton.SetPressedCallback([this]()
		{
			parentRotationSlider.SetValue(0);
			childRotationSlider.SetValue(0);
			parentScaleSlider.SetValue(1);
			this->context.setStatus(u8"Transforms: nested transforms reset");
		});

	toggleParentButton.SetPressedCallback([this]()
		{
			enableParent.SetEnabledFlag(!enableParent.GetNodeEnabledFlag());
			UpdateEnableStateLabel();
			this->context.setStatus(u8"Transforms: toggled parent enabled flag");
		});
	toggleChildButton.SetPressedCallback([this]()
		{
			enableChildA.SetEnabledFlag(!enableChildA.GetNodeEnabledFlag());
			UpdateEnableStateLabel();
			this->context.setStatus(u8"Transforms: toggled orange child enabled flag");
		});

	UpdateEnableStateLabel();
}
UI::NodeTransform TransformsPage::PivotTransform(float x, float y)
{
	return { .position = { 0, 0 }, .parentPivot = { x, y }, .pivot = { x, y }, .size = { 40, 40 } };
}
void TransformsPage::UpdateEnableStateLabel()
{
	auto YesNo = [](bool value) { return value ? StringView("yes") : StringView("no"); };

	enableStateLabel.SetText(ToU8(Format(
		"Parent: flag {}, enabled {}    Orange child: flag {}, enabled {}",
		YesNo(enableParent.GetNodeEnabledFlag()), YesNo(enableParent.IsEnabled()),
		YesNo(enableChildA.GetNodeEnabledFlag()), YesNo(enableChildA.IsEnabled())
	)));
}
