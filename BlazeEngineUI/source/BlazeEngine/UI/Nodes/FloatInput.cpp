#include "pch.h"
#include "BlazeEngine/UI/Nodes/FloatInput.h"

namespace Blaze::UI::Nodes
{
	FloatInput::FloatInput(Node& parent, const NodeTransform& transform, float value, StyleID textStyleID, u8String emptyText, StyleID emptyTextStyleID)
		: TextInputBase(parent, transform, String::Parse(value), textStyleID, std::move(emptyText), emptyTextStyleID), enteredValue(value)
	{
	}
	FloatInput::~FloatInput() = default;
	void FloatInput::OnTextEntered(u8String& text)
	{
		float newEnteredValue;
		if (text.ConvertToDecimal(newEnteredValue))
		{
			if (enteredValue != newEnteredValue)
			{
				enteredValue = newEnteredValue;
				(void)ValueEntered(enteredValue);
			}
		}
		text = u8String::Parse(enteredValue);
	}
	void FloatInput::OnTextDiscarded(u8String& text)
	{
		SetRenderedText(u8String::Parse(enteredValue));
	}
}