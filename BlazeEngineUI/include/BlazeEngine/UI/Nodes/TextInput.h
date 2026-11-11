#pragma once
#include "BlazeEngine/UI/Nodes/TextInputBase.h"

namespace Blaze::UI::Nodes 
{ 	
	class TextInput : public TextInputBase
	{
	public:
		Signaler<u8StringView> TextEntered;

		TextInput(Node& parent, const NodeTransform& transform = { }, u8String text = "", StyleID styleID = { }, u8String emptyText = "Enter text", StyleID emptyTextStyleID = { });
		~TextInput() override;

		inline u8StringView GetEnteredText() const { return enteredText; }
	protected:
		u8String enteredText;

		void OnTextEntered(u8String& text) override;
		void OnTextDiscarded(u8String& text) override;
	};
}