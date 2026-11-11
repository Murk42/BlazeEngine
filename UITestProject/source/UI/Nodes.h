#pragma once

using namespace UI::Nodes;

class LabeledSlider : public EmptyNode
{
public:
	Label label{ *this };
	Slider slider{ *this };

	LabeledSlider(Node& parent, const UI::NodeTransform& transform);
	LabeledSlider(Node& parent, const UI::NodeTransform& transform, u8StringView label, const UI::TextStyle& textStyle, const SliderStyle& sliderStyle);
};