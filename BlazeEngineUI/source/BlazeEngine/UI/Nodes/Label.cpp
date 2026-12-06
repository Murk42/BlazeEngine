#include "pch.h"
#include "BlazeEngine/UI/Nodes/Label.h"
#include <BlazeEngine/UI/Text/WrappedLineTextShaper.h>
#include <algorithm>
#include <cmath>
#include <limits>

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
		//An item is measured and sized by its layout instead
		if (IsManagedByLayout())
			return;

		NodeTransform transform = GetTransform();
		transform.size = Measure(Vec2f(std::numeric_limits<float>::infinity()));
		SetTransform(transform);
	}
	Vec2f Label::Measure(Vec2f available)
	{
		if (text.Empty() || textStyle.fontDataResolver == nullptr)
		{
			textRenderComponent.Clear();
			return Vec2f(0, 0);
		}

		// shortcut: every measure shapes the text again, so an item is shaped once when measured and once when arranged. Cache by width if text shaping shows up in profiles
		const float finalScale = GetFinalScale();
		const TextStyle renderedStyle = textStyle.Scale(finalScale);
		const DefaultTextSeparationData textSeparationData{ text };
		const Text::WrappedLineTextShaper textShaper{ text, renderedStyle, textSeparationData, std::min(wrapWidth, available.x) * finalScale };
		const Text::TextLayoutMetadata layoutMetadata{ textShaper, text, renderedStyle };

		return textRenderComponent.Setup(layoutMetadata, renderedStyle) / finalScale;
	}
	void Label::FinalScaleUpdated(Node& node)
	{
		MarkTransformDirty();
	}
}