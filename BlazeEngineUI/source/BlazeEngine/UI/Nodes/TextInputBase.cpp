#include "pch.h"
#include "BlazeEngine/UI/Nodes/TextInputBase.h"
#include "BlazeEngine/Runtime/IO/Input.h"
#include "BlazeEngine/UI/Text/SingleLineTextShaper.h"

namespace Blaze::UI::Nodes
{
	TextInputBase::TextInputBase(Node& parent, const NodeTransform& transform, u8String text, StyleID textStyleID, u8String emptyText, StyleID emptyTextStyleID)
		: Node(parent, transform), textInputControl(std::move(text)), textStyleID(textStyleID), emptyTextStyleID(emptyTextStyleID), emptyText(std::move(emptyText))
	{
		if (this->emptyTextStyleID == StyleID())
			this->emptyTextStyleID = this->textStyleID;
	}
	TextInputBase::~TextInputBase() = default;
	void TextInputBase::SetRenderedText(u8String newText)
	{
		textInputControl.SetText(std::move(newText));
		InputtedTextConfirmed();
	}
	void TextInputBase::SetTextStyleID(StyleID newStyleID)
	{
		textStyleID = newStyleID;
	}
	void TextInputBase::SetTextStyle(const TextStyle& newTextStyle)
	{
		textStyle = newTextStyle;
	}
	void TextInputBase::SetEmptyText(u8String newEmptyText)
	{
		emptyText = std::move(newEmptyText);

		if (IsDisplayingEmptyText())
			SetupAllRenderComponents();
	}
	void TextInputBase::SetEmptyTextStyleID(StyleID newEmptyTextStyleID)
	{
		emptyTextStyleID = newEmptyTextStyleID;
	}
	void TextInputBase::SetEmptyTextStyle(const TextStyle& newEmptyTextStyle)
	{
		emptyTextStyle = newEmptyTextStyle;

		if (IsDisplayingEmptyText())
			SetupAllRenderComponents();
	}
	void TextInputBase::UpdateStyles(StyleManager& styleManager)
	{
		bool updated = false;
		if (styleManager.IsStyleDirty<TextStyle>(textStyleID))
		{
			textStyle = styleManager.GetStyle<TextStyle>(textStyleID);
			updated = true;
		}
		if (styleManager.IsStyleDirty<TextStyle>(emptyTextStyleID))
		{
			emptyTextStyle = styleManager.GetStyle<TextStyle>(emptyTextStyleID);
			updated = true;
		}

		if (updated)
			SetupAllRenderComponents();
	}
	void TextInputBase::FinalScaleUpdated(Node& node)
	{
		SetupAllRenderComponents();
	}
	void TextInputBase::Deselected(const DeselectedEvent& signal)
	{
		InputtedTextConfirmed();
	}
	void TextInputBase::PressableFlagChanged()
	{
		SetupAllRenderComponents();
	}
	void TextInputBase::Pressed()
	{
		textInputComponent.StartInputtingText();
	}
	void TextInputBase::KeyDown(const KeyDownEvent& signal)
	{
		switch (signal.key)
		{
		case Input::Key::ENTER:
			if (textInputComponent.IsInputtingText())
				InputtedTextConfirmed();
			else
			{
				textInputComponent.StartInputtingText();
				SetupAllRenderComponents();
			}
			break;
		case Input::Key::ESCAPE:
			InputtedTextDiscarded();
			break;
		default:
			break;
		}
	}
	void TextInputBase::InputtedTextChanged()
	{
		SetupAllRenderComponents();
	}
	void TextInputBase::CursorStateChanged()
	{
		SetupCursorRenderComponent();
	}
	void TextInputBase::MouseHitStatusChanged(const MouseHitStatusChangedEvent& signal)
	{
		if (buttonComponent.IsPressable())
		{
			if (signal.newHitStatus != Node::HitStatus::NotHit)
				Input::SetCursorType(Input::CursorType::Text);
			else
				Input::SetCursorType(Input::CursorType::Default);
		}
	}
	void TextInputBase::InputtingTextFlagChanged(TextInputComponent& component)
	{
		SetupAllRenderComponents();
	}
	void TextInputBase::InputtedTextConfirmed()
	{
		u8String text = textInputControl.GetText();
		OnTextEntered(text);

		if (text != textInputControl.GetText())
			textInputControl.SetText(std::move(text));

		textInputComponent.StopInputtingText();
	}
	void TextInputBase::InputtedTextDiscarded()
	{
		u8String text = textInputControl.GetText();
		OnTextDiscarded(text);

		if (text != textInputControl.GetText())
			textInputControl.SetText(std::move(text));

		textInputComponent.StopInputtingText();
	}
	void TextInputBase::SetupAllRenderComponents()
	{
		SetupTextRenderComponent();
		SetupCursorRenderComponent();
	}
	void TextInputBase::SetupTextRenderComponent()
	{
		u8StringView renderedText;
		TextStyle renderedStyle;

		if (IsDisplayingEmptyText())
		{
			renderedStyle = emptyTextStyle;
			renderedText = emptyText;
		}
		else
		{
			renderedStyle = textStyle;
			renderedText = textInputControl.GetText();
		}

		renderedStyle = renderedStyle.Scale(GetFinalScale());

		if (renderedStyle.fontDataResolver == nullptr)
		{
			textLayoutMetadata.Clear();
			textRenderComponent.Clear();
			cursorRenderComponent.Clear();
			fontSize.Release();
			return;
		}

		fontSize = renderedStyle.fontDataResolver->AcquireFontSize(renderedStyle.fontHeight);
		const Text::SingleLineTextShaper textShaper{ renderedText, renderedStyle };
		textLayoutMetadata.Setup(textShaper, renderedText, renderedStyle);
		textRenderComponent.Setup(textLayoutMetadata, renderedStyle);
		cursorRenderComponent.SetStyle(renderedStyle);
	}
	void TextInputBase::SetupCursorRenderComponent()
	{
		if (textInputComponent.IsInputtingText())
		{
			cursorRenderComponent.SetHideFlag(false);
			cursorRenderComponent.Setup(textInputControl, textLayoutMetadata);
		}
		else
			cursorRenderComponent.SetHideFlag(true);
	}
	bool TextInputBase::IsDisplayingEmptyText() const
	{
		return !textInputComponent.IsInputtingText() && textInputControl.GetText().Empty();
	}
}
