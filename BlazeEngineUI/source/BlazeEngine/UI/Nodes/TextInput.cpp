#include "pch.h"
#include "BlazeEngine/UI/Nodes/TextInput.h"
#include "BlazeEngine/Runtime/IO/Input.h"
#include "BlazeEngine/UI/Text/SingleLineTextShaper.h"

namespace Blaze::UI::Nodes
{
	TextInput::TextInput(Node& parent, const NodeTransform& transform, u8String text, StyleID styleID, u8String emptyText, StyleID emptyTextStyleID)
		: TextInputBase(parent, transform, std::move(text), styleID, std::move(emptyText), emptyTextStyleID), enteredText(GetRenderedText())
	{
	}
	TextInput::~TextInput() = default;

	void TextInput::OnTextEntered(u8String& text)
	{
		if (text == enteredText)
			return;

		enteredText = text;
		(void)TextEntered(enteredText);
	}

	void TextInput::OnTextDiscarded(u8String& text)
	{
		text = enteredText;
	}
	
}
