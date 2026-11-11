#pragma once
#include "BlazeEngine/UI/Nodes/TextInputBase.h"

namespace Blaze::UI::Nodes
{
	class FloatInput : public TextInputBase
	{
	public:
		Signaler<float> ValueEntered;

		FloatInput(Node& parent, const NodeTransform& transform = { }, float value = 0.0f, StyleID textStyleID = { }, u8String emptyText = { }, StyleID emptyTextStyleID = { });
		~FloatInput() override;

		inline float GetEnteredValue() const { return enteredValue; }
	protected:
		float enteredValue;

		void OnTextEntered(u8String& text) override;
		void OnTextDiscarded(u8String& text) override;
	};
}