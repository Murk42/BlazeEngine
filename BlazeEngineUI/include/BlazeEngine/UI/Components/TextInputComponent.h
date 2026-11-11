#pragma once
#include "BlazeEngine/UI/Text/TextInputControl.h"
#include <BlazeEngine/UI/Text/TextLayoutMetadata.h>
#include "BlazeEngine/UI/Components/ButtonComponent.h"

namespace Blaze::UI
{
	class TextInputComponent : public Component
	{
	public:
		enum class InputType
		{
			SingleLine,
			MultiLine
		};

		Signaler<TextInputComponent&> InputtingTextFlagChanged;

		TextInputComponent(InputComponent& inputComponent, Text::TextInputControl& textInputControl, Text::TextLayoutMetadata& textLayoutMetadata, InputType inputType);
		~TextInputComponent() override;

		void StartInputtingText();
		void StopInputtingText();

		void SetInputtedText(u8String text);
		inline u8StringView GetInputtedText() const { return inputControl.GetText(); }
		inline bool IsInputtingText() const { return inputtingText; }
	private:
		const InputType inputType;
		InputComponent& inputComponent;
		Text::TextInputControl& inputControl;
		Text::TextLayoutMetadata& layoutMetadata;
		bool inputtingText : 1;
		bool mouseDown : 1;

		void FilterInputtedText(u8String& text);

		void MouseButtonDown(const MouseButtonDownEvent& event);
		SIGNAL_SUBSCRIPTION(TextInputComponent, MouseButtonDown, inputComponent.MouseButtonDown);

		void MouseButtonUp(const MouseButtonUpEvent& event);
		SIGNAL_SUBSCRIPTION(TextInputComponent, MouseButtonUp, inputComponent.MouseButtonUp);

		void MouseMotion(const MouseMotionEvent& event);
		SIGNAL_SUBSCRIPTION(TextInputComponent, MouseMotion, inputComponent.MouseMotion);

		void KeyDown(const KeyDownEvent& event);
		SIGNAL_SUBSCRIPTION(TextInputComponent, KeyDown, inputComponent.KeyDown);

		void TextInput(const TextInputEvent& event);
		SIGNAL_SUBSCRIPTION(TextInputComponent, TextInput, inputComponent.TextInput);
	};
}
