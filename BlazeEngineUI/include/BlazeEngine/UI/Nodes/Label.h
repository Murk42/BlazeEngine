#pragma once
#include "BlazeEngine/UI/Components/TextRenderComponent.h"
#include "BlazeEngine/UI/Core/Node.h"
#include "BlazeEngine/UI/Text/TextStyle.h"
#include "BlazeEngine/UI/Text/TextSeparations.h"

namespace Blaze::UI::Nodes
{
	class BLAZE_API Label : public Node
	{
	public:
		Label(Node& parent, const NodeTransform& transform = { }, StyleID textStyleID = { }, u8String text = "");
		~Label() override;

		void SetText(u8String newText);
		void SetTextStyleID(StyleID newStyleID);
		void SetTextStyle(const TextStyle& newTextStyle);
		void SetWrapWidth(float newWrapWidth);

		inline u8StringView GetText() { return text; }
		inline StyleID GetTextStyleID() const { return textStyleID; }
		inline const TextStyle& GetTextStyle() const { return textStyle; }
		inline float GetWrapWidth() const { return wrapWidth; }
		
		void SetBlocksHitTestFlag(bool newBlocksHitTest);
		inline bool GetBlocksHitTestFlag() const { return blocksHitTest; }

		HitStatus HitTest(Vec2f screenPosition) override;
		void UpdateStyles(StyleManager& styleManager) override;
		void UpdateTransform() override;
	private:
		TextRenderComponent textRenderComponent{ *this };

		u8String text;
		TextStyle textStyle;
		StyleID textStyleID;
		float wrapWidth = FLT_MAX;

		bool blocksHitTest : 1 = true;

		void FinalScaleUpdated(Node& node);
		SIGNAL_SUBSCRIPTION(Label, FinalScaleUpdated, Node::FinalScaleUpdated);
	};
}