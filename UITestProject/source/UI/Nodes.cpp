#include "pch.h"
#include "Nodes.h"

LabeledSlider::LabeledSlider(Node& parent, const UI::NodeTransform& transform)
	: EmptyNode(parent, transform)
{
}

LabeledSlider::LabeledSlider(Node& parent, const UI::NodeTransform& transform, u8StringView labelText, const UI::TextStyle& textStyle, const SliderStyle& sliderStyle)
	: LabeledSlider(parent, transform)
{
	slider.SetTransform({ .position = { 2, 2 }, .parentPivot = {0, 0}, .pivot = {0, 0}, .size = {196, 12} });
	slider.SetStyle(sliderStyle);

	label.SetTransform({ .position = { 3, -3 }, .parentPivot = {0, 1}, .pivot = {0, 1} });
	label.SetText(labelText);
	label.SetTextStyle(textStyle);
}