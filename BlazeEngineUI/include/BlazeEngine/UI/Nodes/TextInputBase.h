#pragma once
#include "BlazeEngine/UI/Components/TextInputComponent.h"
#include "BlazeEngine/UI/Components/TextRenderComponent.h"
#include "BlazeEngine/UI/Components/CursorRenderComponent.h"

namespace Blaze::UI::Nodes
{
	class TextInputBase : public Node
	{
	public:
		TextInputBase(Node& parent, const NodeTransform& transform = { }, u8String text = "", StyleID textStyleID = { }, u8String emptyText = "Enter text", StyleID emptyTextStyleID = { });
		~TextInputBase() override;

		void SetRenderedText(u8String newText);
		void SetTextStyleID(StyleID newStyleID);
		void SetTextStyle(const TextStyle& newTextStyle);
		void SetEmptyText(u8String newEmptyText);
		void SetEmptyTextStyleID(StyleID newEmptyTextStyleID);
		void SetEmptyTextStyle(const TextStyle& newEmptyTextStyle);

		inline u8StringView GetRenderedText() const { return textInputControl.GetText(); }
		inline u8StringView GetEmptyText() const { return emptyText; }
		inline TextStyle GetTextStyle() const { return textStyle; }
		inline StyleID GetTextStyleID() const { return textStyleID; }
		inline TextStyle GetEmptyTextStyle() const { return emptyTextStyle; }
		inline StyleID GetEmptyTextStyleID() const { return emptyTextStyleID; }

		void UpdateStyles(StyleManager& styleManager) override;
	protected:
		virtual void OnTextEntered(u8String& text) = 0;
		virtual void OnTextDiscarded(u8String& text) = 0;
	private:
		Text::TextInputControl textInputControl;
		Text::TextLayoutMetadata textLayoutMetadata;

		InputComponent inputComponent{ *this };
		ButtonComponent buttonComponent{ inputComponent };
		TextInputComponent textInputComponent{ inputComponent, textInputControl, textLayoutMetadata, TextInputComponent::InputType::SingleLine };
		TextRenderComponent textRenderComponent{ *this };
		CursorRenderComponent cursorRenderComponent{ *this };

		StyleID textStyleID;
		TextStyle textStyle;
		StyleID emptyTextStyleID;
		TextStyle emptyTextStyle;
		FontSizeHandle fontSize; //keeps the shaping cache of the rendered font size alive between shapes

		u8String emptyText;

		void FinalScaleUpdated(Node& node);
		SIGNAL_SUBSCRIPTION(TextInputBase, FinalScaleUpdated, Node::FinalScaleUpdated);

		void Deselected(const DeselectedEvent& signal);
		SIGNAL_SUBSCRIPTION(TextInputBase, Deselected, inputComponent.Deselected);

		void PressableFlagChanged();
		SIGNAL_SUBSCRIPTION(TextInputBase, PressableFlagChanged, buttonComponent.PressableFlagChanged);

		void Pressed();
		SIGNAL_SUBSCRIPTION(TextInputBase, Pressed, buttonComponent.Pressed);

		void KeyDown(const KeyDownEvent& signal);
		SIGNAL_SUBSCRIPTION(TextInputBase, KeyDown, inputComponent.KeyDown);

		void InputtedTextChanged();
		SIGNAL_SUBSCRIPTION(TextInputBase, InputtedTextChanged, textInputControl.TextChanged);

		void CursorStateChanged();
		SIGNAL_SUBSCRIPTION(TextInputBase, CursorStateChanged, textInputControl.GetCursorControl().StateChanged);

		void MouseHitStatusChanged(const MouseHitStatusChangedEvent& signal);
		SIGNAL_SUBSCRIPTION(TextInputBase, MouseHitStatusChanged, inputComponent.MouseHitStatusChanged);

		void InputtingTextFlagChanged(TextInputComponent& component);
		SIGNAL_SUBSCRIPTION(TextInputBase, InputtingTextFlagChanged, textInputComponent.InputtingTextFlagChanged);

		void InputtedTextConfirmed();
		void InputtedTextDiscarded();

		void SetupAllRenderComponents();
		void SetupTextRenderComponent();
		void SetupCursorRenderComponent();

		bool IsDisplayingEmptyText() const;
	};
}
