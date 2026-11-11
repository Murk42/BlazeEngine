#include "pch.h"
#include "BlazeEngine/UI/Components/TextInputComponent.h"
#include "BlazeEngine/UI/Input/IInputSystem.h"
#include "BlazeEngine/Core/String/StringCharIterator.h"
#include "BlazeEngine/Runtime/IO/Input.h"
#include <BlazeEngine/UI/Text/WrappedLineTextShaper.h>
#include "BlazeEngine/UI/Text/TextSeparations.h"
#include <cctype>

namespace Blaze::UI
{
	namespace
	{
		class TextInputSeparationData final : public DefaultTextSeparationData
		{
		public:
			explicit TextInputSeparationData(u8StringView string)
			{
				SetText(string);
			}

		protected:
			bool IsAdditionalWordCharacter(UnicodeChar character) override
			{
				return true;
			}
		};

		class TextInputTextShaper final : public Text::WrappedLineTextShaper
		{
		public:
			TextInputTextShaper(u8StringView textContext, const TextStyle& textStyle, const TextSeparationDataBase& textSeparationData, float maxWidth)
				: WrappedLineTextShaper(textContext, textStyle, textSeparationData, maxWidth)
			{

			}
		protected:
			bool ShouldIncludeAtEnd(UnicodeChar character) const override
			{
				return false;
			}
		};

		struct StringRange
		{
			uintMem begin;
			uintMem end;
		};

		constexpr bool IsSpace(const UnicodeChar& ch)
		{
			return ch.IsASCII() && isspace(ch.Value());
		}
		constexpr bool IsNewLine(const UnicodeChar& ch)
		{
			return ch.Value() == U'\n';
		}

		template<typename Test>
		constexpr StringRange FindRange(u8StringView text, uintMem startIndex, const Test& test)
		{
			StringRange range{ .begin = startIndex, .end = startIndex };

			while (range.begin != 0)
			{
				UnicodeChar ch;
				const uintMem chSize = ch.FromLastCodePoints(text.SubString(0, range.begin));

				if (chSize == 0 || test(ch))
					break;

				range.begin -= chSize;
			}

			while (range.end != text.Count())
			{
				UnicodeChar ch;
				const uintMem chSize = ch.FromFirstCodePoints(text.SubString(range.end));

				if (chSize == 0 || test(ch))
					break;

				range.end += chSize;
			}

			return range;
		}

		constexpr StringRange FindWordAt(u8StringView text, uintMem startIndex)
		{
			return FindRange(text, startIndex, IsSpace);
		}
		constexpr StringRange FindLineAt(u8StringView text, uintMem startIndex)
		{
			return FindRange(text, startIndex, IsNewLine);
		}

		constexpr uintMem SkipForwardsToWord(u8StringView text, uintMem index)
		{
			while (index != text.Count())
			{
				UnicodeChar ch;
				const uintMem chSize = ch.FromFirstCodePoints(text.SubString(index));

				if (chSize == 0 || !IsSpace(ch))
					break;

				index += chSize;
			}

			return index;
		}
		constexpr uintMem SkipBackwardsToWord(u8StringView text, uintMem index)
		{
			while (index != 0)
			{
				UnicodeChar ch;
				const uintMem chSize = ch.FromLastCodePoints(text.SubString(0, index));

				if (chSize == 0 || !IsSpace(ch))
					break;

				index -= chSize;
			}

			return index;
		}
	}

	TextInputComponent::TextInputComponent(InputComponent& inputComponent, Text::TextInputControl& textInputControl, Text::TextLayoutMetadata& textLayoutMetadata, InputType inputType) :
		Component(inputComponent.node), inputComponent(inputComponent), inputControl(textInputControl), layoutMetadata(textLayoutMetadata), inputType(inputType), inputtingText(false)
	{
	}

	TextInputComponent::~TextInputComponent() = default;
	void TextInputComponent::StartInputtingText()
	{
		if (inputtingText == true)
			return;

		inputtingText = true;

		(void)InputtingTextFlagChanged(*this);
	}
	void TextInputComponent::StopInputtingText()
	{
		if (inputtingText == false)
			return;

		inputtingText = false;

		(void)InputtingTextFlagChanged(*this);
	}
	void TextInputComponent::SetInputtedText(u8String text)
	{
		inputControl.SetText(std::move(text));
	}
	void TextInputComponent::FilterInputtedText(u8String& text)
	{
		switch (inputType)
		{
		case InputType::SingleLine: {
			uintMem i = text.Find("\n");

			while (i == text.Count())
			{
				text.Erase(static_cast<intMem>(i));

				i = text.Find("\n");
			}
			break;
		}
		case InputType::MultiLine:
			break;
		}
	}
	void TextInputComponent::MouseButtonDown(const MouseButtonDownEvent& event)
	{
		if (event.button != Input::MouseButton::Left)
			return;

		StartInputtingText();

		switch (event.combo)
		{
		case 1:
		{
			const uintMem index = layoutMetadata.HitTestCharacters(node.TransformFromFinalToLocalSpace(event.pos) * node.GetFinalScale());
			inputControl.MoveCursorTo(index, Input::GetKeyState(Input::Key::LSHIFT) || Input::GetKeyState(Input::Key::RSHIFT));
			break;
		}
		case 2:
		{
			const auto [begin, end] = FindWordAt(inputControl.GetText(), inputControl.GetCursorPos());
			inputControl.SetFocus(begin, end);
			break;
		}
		case 3:
		{
			const auto [begin, end] = FindLineAt(inputControl.GetText(), inputControl.GetCursorPos());
			inputControl.SetFocus(begin, end);
			break;
		}
		default: 
			break;
		}
	}
	void TextInputComponent::MouseButtonUp(const MouseButtonUpEvent& event)
	{
		mouseDown = false;
	}
	void TextInputComponent::MouseMotion(const MouseMotionEvent& event)
	{
		if (!mouseDown)
			return;

		const uintMem index = layoutMetadata.HitTestCharacters(node.TransformFromFinalToLocalSpace(event.pos) * node.GetFinalScale());
		inputControl.MoveCursorTo(index, true);
	}
	void TextInputComponent::KeyDown(const KeyDownEvent& event)
	{
		if (!inputtingText)
			return;

		const bool shift = static_cast<bool>(event.modifier & Input::KeyModifier::SHIFT);
		const bool ctrl = static_cast<bool>(event.modifier & Input::KeyModifier::CTRL);

		switch (event.key)
		{
		case Input::Key::ENTER:
			if (shift)
				inputControl.InsertAtCursor("\n");
			break;
		case Input::Key::BACKSPACE:
			if (inputControl.IsSelectionEmpty())
			{
				if (ctrl)
				{
					const u8StringView text = inputControl.GetText();
					const uintMem pos = SkipBackwardsToWord(text, inputControl.GetCursorPos());
					const auto [begin, end] = FindWordAt(text, pos);

					inputControl.EraseToCursor(begin);
				}
				else
					inputControl.EraseBeforeCursor();
			}
			else
				inputControl.EraseSelection();
			break;
		case Input::Key::DELETE:
			if (inputControl.IsSelectionEmpty())
			{
				if (ctrl)
				{
					const u8StringView text = inputControl.GetText();
					const auto [begin, end] = FindWordAt(text, inputControl.GetCursorPos());
					const uintMem pos = SkipForwardsToWord(text, end);

					inputControl.EraseToCursor(pos);
				}
				else
					inputControl.EraseAfterCursor();
			}
			else
				inputControl.EraseSelection();
			break;
		case Input::Key::LEFT:
			if (inputControl.IsSelectionEmpty() || shift)
			{
				if (inputControl.GetCursorPos() != 0)
				{
					if (ctrl)
					{
						const u8StringView text = inputControl.GetText();
						const uintMem pos = SkipBackwardsToWord(text, inputControl.GetCursorPos());
						const auto[begin, end] = FindWordAt(text, pos);
						inputControl.MoveCursorTo(begin, shift);
					}
					else
						inputControl.MoveCursorGraphemeLeft(shift);
				}
			}
			else
				inputControl.MoveCursorTo(inputControl.GetSelectionBeginning(), false);
			break;
		case Input::Key::RIGHT:
			if (inputControl.IsSelectionEmpty() || shift)
			{
				if (inputControl.GetCursorPos() != inputControl.GetText().Count())
				{
					if (ctrl)
					{
						const u8StringView text = inputControl.GetText();
						const auto [begin, end] = FindWordAt(text, inputControl.GetCursorPos());
						const uintMem pos = SkipForwardsToWord(text, end);
						inputControl.MoveCursorTo(pos, shift);
					}
					else
						inputControl.MoveCursorGraphemeRight(shift);
				}
			}
			else
				inputControl.MoveCursorTo(inputControl.GetSelectionEnd(), false);
			break;
		case Input::Key::UP:
		{
			auto characterLayoutData = layoutMetadata.GetCharacterData(inputControl.GetCursorPos());

			if (characterLayoutData.lineIndex == 0)
				break;

			Vec2f cursorPos = layoutMetadata.GetCursorPosBeforeCharacter(inputControl.GetCursorPos());

			inputControl.MoveCursorTo(layoutMetadata.HitTestLineCharacters(cursorPos, characterLayoutData.lineIndex - 1), shift);
			break;
		}
		case Input::Key::DOWN:
		{
			auto characterLayoutData = layoutMetadata.GetCharacterData(inputControl.GetCursorPos());

			if (characterLayoutData.lineIndex >= layoutMetadata.GetLineCount() - 1)
				break;

			Vec2f cursorPos = layoutMetadata.GetCursorPosBeforeCharacter(inputControl.GetCursorPos());

			inputControl.MoveCursorTo(layoutMetadata.HitTestLineCharacters(cursorPos, characterLayoutData.lineIndex + 1), shift);
			break;
		}
		case Input::Key::HOME:
		{
			auto characterLayoutData = layoutMetadata.GetCharacterData(inputControl.GetCursorPos());
			auto lineLayoutData = layoutMetadata.GetLineData(characterLayoutData.lineIndex);

			inputControl.MoveCursorTo(lineLayoutData.firstCharacter, shift);
			break;
		}
		case Input::Key::END:
		{
			auto characterLayoutData = layoutMetadata.GetCharacterData(inputControl.GetCursorPos());
			auto nextLineLayoutData = layoutMetadata.GetLineData(characterLayoutData.lineIndex + 1);

			inputControl.MoveCursorTo(nextLineLayoutData.firstCharacter - 1, shift);
			break;
		}
		case Input::Key::A:
		{
			if (ctrl)
			{
				inputControl.MoveCursorTo(0, false);
				inputControl.MoveCursorTo(inputControl.GetText().Count(), true);
			}
			break;
		}
		case Input::Key::C:
		{
			if (ctrl)
			{
				uintMem begin = inputControl.GetSelectionBeginning();
				uintMem end = inputControl.GetSelectionEnd();

				u8StringView selectedString = inputControl.GetText().SubString(static_cast<intMem>(begin), static_cast<intMem>(end));

				Input::SetClipboardText(selectedString);
			}
			break;
		}
		case Input::Key::V:
		{
			if (ctrl)
			{
				u8String clipboardString = Input::GetClipboardText();
				FilterInputtedText(clipboardString);

				inputControl.InsertAtCursor(clipboardString);
			}
			break;
		}
		case Input::Key::X:
		{
			if (ctrl)
			{
				uintMem begin = inputControl.GetSelectionBeginning();
				uintMem end = inputControl.GetSelectionEnd();

				u8StringView selectedString = inputControl.GetText().SubString(static_cast<intMem>(begin), static_cast<intMem>(end));

				Input::SetClipboardText(selectedString);

				inputControl.EraseSelection();
			}
			break;
		}
		default:
			break;
		}
	}
	void TextInputComponent::TextInput(const TextInputEvent& event)
	{
		if (!inputtingText)
			return;

		u8String string = event.string;
		FilterInputtedText(string);
		inputControl.InsertAtCursor(string);
	}
}