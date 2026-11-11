#include "pch.h"
#include "BlazeEngine/UI/Nodes/Label.h"
#include <BlazeEngine/UI/Text/WrappedLineTextShaper.h>
#include <cmath>

namespace Blaze::UI::Nodes
{
	Label::Label(Node& parent, const NodeTransform& transform, StyleID textStyleID, u8String text)
		: Node(parent, transform), text(std::move(text)), textStyleID(textStyleID)
	{
	}
	Label::~Label() = default;

	void Label::SetText(u8String newText)
	{
		if (text == newText)
			return;

		text = std::move(newText);
		MarkTransformDirty();
	}
	void Label::SetTextStyleID(StyleID newStyleID)
	{
		textStyleID = newStyleID;
	}
	void Label::SetTextStyle(const TextStyle& newTextStyle)
	{		
		if (textStyle == newTextStyle)
			return;

		textStyle = std::move(newTextStyle);
		MarkTransformDirty();
	}
	void Label::SetWrapWidth(float newWrapWidth)
	{
		if (wrapWidth == newWrapWidth)
			return;

		wrapWidth = newWrapWidth;
		MarkTransformDirty();
	}
	void Label::SetBlocksHitTestFlag(bool newBlocksHitTest)
	{
		blocksHitTest = newBlocksHitTest;
	}
	auto Label::HitTest(Vec2f screenPosition) -> HitStatus
	{
		const HitStatus hitStatus = Node::HitTest(screenPosition);

		return blocksHitTest ? hitStatus : (hitStatus == HitStatus::NotHit ? hitStatus : HitStatus::HitNotBlocking);
	}
	void Label::UpdateStyles(StyleManager& styleManager)
	{
		if (textStyleID == StyleID())
			return;

		const TextStyle newTextStyle = styleManager.GetStyle<TextStyle>(textStyleID);

		if (textStyle == newTextStyle)
			return;

		textStyle = newTextStyle;
		MarkTransformDirty();
	}
	void Label::UpdateTransform()
	{
		Vec2f textFinalSize;

		if (text.Empty() || textStyle.fontDataResolver == nullptr)
		{
			textRenderComponent.Clear();
			textFinalSize = Vec2f(0, 0);
		}
		else
		{
			const TextStyle renderedStyle = textStyle.Scale(GetFinalScale());
			const DefaultTextSeparationData textSeparationData{ text };
			const Text::WrappedLineTextShaper textShaper{ text, renderedStyle, textSeparationData, wrapWidth * GetFinalScale() };
			const Text::TextLayoutMetadata layoutMetadata{ textShaper, text, renderedStyle };

			textFinalSize = textRenderComponent.Setup(layoutMetadata, renderedStyle);
		}

		NodeTransform transform = GetTransform();
		transform.size = textFinalSize / GetFinalScale();
		SetTransform(transform);
	}
	void Label::FinalScaleUpdated(Node& node)
	{
		MarkTransformDirty();
	}
}