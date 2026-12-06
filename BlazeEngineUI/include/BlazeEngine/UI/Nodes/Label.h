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
		/*
			Returns the size of the text wrapped to the smaller of the wrap width and the available width. Also sets up the
			text rendering, so the last measure decides what is drawn. The text is shaped again only when that result
			changes
		*/
		Vec2f Measure(Vec2f available) override;
	private:
		TextRenderComponent textRenderComponent{ *this };

		u8String text;
		TextStyle textStyle;
		StyleID textStyleID;
		float wrapWidth = FLT_MAX;
		FontSizeHandle fontSize; //keeps the shaping cache of the rendered font size alive between shapes

		//Measure cache, in local units. naturalSize is the size of the unwrapped text. shapedLimit is the wrap limit
		//textRenderComponent was set up with (infinite for the unwrapped text) and shapedSize the size it gave
		Vec2f naturalSize;
		Vec2f shapedSize;
		float shapedLimit = 0.0f;

		bool blocksHitTest : 1 = true;
		bool measureCacheValid : 1 = false;

		//Shapes the text wrapped to the limit (in local units), sets up textRenderComponent with it and returns its size
		Vec2f Shape(float limit);
		void InvalidateMeasureCache();
		void FinalScaleUpdated(Node& node);
		SIGNAL_SUBSCRIPTION(Label, FinalScaleUpdated, Node::FinalScaleUpdated);
	};
}