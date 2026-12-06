#include "pch.h"
#include "Screens/Pages/TestPage.h"
#include <cmath>

void SetNodeRotation(UI::Node& node, float degrees)
{
	UI::NodeTransform transform = node.GetTransform();
	transform.rotation = DegreesToRadians(degrees);
	node.SetTransform(transform);
}
void SetNodePosition(UI::Node& node, Vec2f position)
{
	UI::NodeTransform transform = node.GetTransform();
	transform.position = position;
	node.SetTransform(transform);
}
bool IsMultipleOf90Degrees(float degrees)
{
	const float quarterTurns = DegreesToRadians(degrees) / (static_cast<float>(Math::PI) * 0.5f);
	return std::abs(quarterTurns - std::round(quarterTurns)) <= 1e-4f;
}

static u8String MakeExpectedText(const u8String& expected)
{
	u8String text = u8"Expected: ";
	text += expected;
	return text;
}

FitStack::FitStack(UI::Node& owner, Direction direction, float spacing, ArrayView<UI::Node&> items)
	: StackLayout(owner, { .direction = direction, .spacing = spacing, .xSizing = UI::LayoutSizing::FitContent, .ySizing = UI::LayoutSizing::FitContent })
{
	for (auto& item : items)
		AddItem(item);
}

TestSection::TestSection(UI::Node& parent, Vec2f frameSize, u8String title, u8String expected)
	: EmptyNode(parent, Size(frameSize.x, 0.0f)),
	titleLabel(*this, UI::NodeTransform(), "default16", std::move(title)),
	frame(*this, Size(frameSize.x, frameSize.y), "test.frame"),
	expectedLabel(*this, UI::NodeTransform(), "default14Dim", MakeExpectedText(expected)),
	controls(*this, Size(0.0f, 0.0f)),
	layout(*this, { Vertical, 6.0f }, { { titleLabel, 0.0f}, { frame, 0.0f}, { expectedLabel, 0.0f} , {controls, 0.0f}  })
{
	//The width stays the frame's, so the items are measured with it available and the expected text wraps to it
	layout.SetSizing(UI::LayoutSizing::Fixed, UI::LayoutSizing::FitContent);
}

ValueSlider::ValueSlider(UI::Node& parent, const UI::NodeTransform& transform, u8String name, float min, float max, float initial, StringView valueFormat, std::function<void(float)> changed)
	: EmptyNode(parent, transform), min(min), max(max), valueFormat(valueFormat), changed(std::move(changed)),
	nameLabel(*this, { .position = { 0, 0 }, .parentPivot = { 0, 0.5f }, .pivot = { 0, 0.5f } }, "default16", std::move(name)),
	slider(*this, { .position = { 110, 0 }, .parentPivot = { 0, 0.5f }, .pivot = { 0, 0.5f }, .size = { transform.size.x - 200, 20 } }, (initial - min) / (max - min)),
	valueLabel(*this, { .position = { 0, 0 }, .parentPivot = { 1, 0.5f }, .pivot = { 1, 0.5f } }, "default16", u8"")
{
	UpdateValueLabel();

	slider.SetValueChangedCallback([this](float)
		{
			UpdateValueLabel();

			if (this->changed)
				this->changed(GetValue());
		});
}
void ValueSlider::SetValue(float value)
{
	slider.SetValue((value - min) / (max - min));
}
float ValueSlider::GetValue() const
{
	return min + (max - min) * slider.GetValue();
}
void ValueSlider::UpdateValueLabel()
{
	valueLabel.SetText(ToU8(Format(valueFormat, GetValue())));
}

TestPage::TestPage(UI::Node& parent, TestContext& context, u8String title, u8String description)
	: EmptyNode(parent, At(0, 0)), context(context),
	titleLabel(*this, UI::NodeTransform(), "default20", std::move(title)),
	descriptionLabel(*this, UI::NodeTransform(), "default14Dim", std::move(description)),
	content(*this, Size(0, 0)),
	layout(*this, Vertical, 16.0f, { titleLabel, descriptionLabel, content })
{
	layout.SetPadding({ .left = 20, .top = 20 });
	descriptionLabel.SetWrapWidth(1500);
}
