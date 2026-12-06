#include "pch.h"
#include "BlazeEngine/UI/Nodes/LabeledButton.h"

#include "BlazeEngine/Core/Console/Console.h"
#include "BlazeEngine/Runtime/IO/Input.h"
#include "BlazeEngine/UI/Text/SingleLineTextShaper.h"
#include "BlazeEngine/UI/Text/TextSeparations.h"

namespace Blaze::UI::Nodes
{
	LabeledButton::LabeledButton(Node& parent)
		: Node(parent)
	{
		SetClipChildrenFlag(true);
	}
	LabeledButton::LabeledButton(Node& parent, const NodeTransform& transform, const StyleID& style, u8StringView text)
		: Node(parent, transform), styleID(style), text(text)
	{
		SetClipChildrenFlag(true);
		MarkRenderDataDirty();
	}
	void LabeledButton::SetPressedCallback(const std::function<void()>& callback)
	{
		this->pressedCallback = callback;
	}
	void LabeledButton::SetText(u8StringView newText)
	{
		text = newText;
		MarkRenderDataDirty();
	}
	void LabeledButton::SetStyleID(StyleID newStyleID)
	{
		this->styleID = newStyleID;
	}
	void LabeledButton::SetStyle(const LabeledButtonStyle& newStyle)
	{
		this->styleID = StyleID();
		this->style = newStyle;
		MarkRenderDataDirty();
	}
	StyleID LabeledButton::GetStyleID() const
	{
		return styleID;
	}
	LabeledButtonStyle LabeledButton::GetStyle() const
	{
		return style;
	}
	void LabeledButton::UpdateStyles(StyleManager& styleManager)
	{
		if (styleID != StyleID())
		{
			style = styleManager.GetStyle<LabeledButtonStyle>(styleID);
			MarkRenderDataDirty();
			UpdateColor();
		}

		if (style.textStyle != StyleID())
		{
			textStyle = styleManager.GetStyle<TextStyle>(style.textStyle);


			auto transform = GetFinalTransform();
			float finalScale = GetFinalScale();
			textRenderComponent.SetClipRect({
				Vec2f(style.panelStyle.borderThickness) * finalScale,
				transform.size - Vec2f(style.panelStyle.borderThickness) * finalScale
				});

			MarkRenderDataDirty();
		}
	}

	void LabeledButton::UpdateRenderData()
	{
		const auto& finalTransform = GetFinalTransform();

		panelRenderComponent.SetTransform({}, finalTransform.size);
		
		if (text.Empty() || textStyle.fontDataResolver == nullptr)
		{
			if (text.Empty())
				BLAZE_LOG_INFO("Not rendering text because text is empty\n");
			else
				BLAZE_LOG_INFO("Not rendering text because fontDataResolver is nullptr\n");
			textRenderComponent.Clear();
			fontSize.Release();
		}
		else
		{
			const TextStyle renderedStyle = textStyle.Scale(GetFinalScale());
			fontSize = renderedStyle.fontDataResolver->AcquireFontSize(renderedStyle.fontHeight);
			const Text::SingleLineTextShaper textShaper{ text, renderedStyle };
			const Text::TextLayoutMetadata layoutMetadata{ textShaper, text, renderedStyle };

			textSize = textRenderComponent.Setup(layoutMetadata, renderedStyle);

			textRenderComponent.SetOffset((GetFinalTransform().size - textSize * Vec2f(1, 0.8)) / 2);
		}

	}

	static float Mix(float a, float b, float t)
	{
		return b * t + a * (1 - t);
	}
	static ColorRGBAf Mix(ColorRGBAf a, ColorRGBAf b)
	{
		return { Mix(a.r, b.r, b.a), Mix(a.g, b.g, b.a), Mix(a.b, b.b, b.a), a.a };
	}
	void LabeledButton::UpdateColor()
	{
		PanelStyle panelStyle = style.panelStyle;

		if (buttonComponent.IsDown())
		{
			panelStyle.fillColor = Mix(panelStyle.fillColor, style.pressedTint);
			panelStyle.borderColor = Mix(panelStyle.borderColor, style.pressedTint);
		}
		else if (buttonComponent.IsMouseOver())
		{
			panelStyle.fillColor = Mix(panelStyle.fillColor, style.highlightTint);
			panelStyle.borderColor = Mix(panelStyle.borderColor, style.highlightTint);
		}
		else
		{
			panelStyle.fillColor = panelStyle.fillColor;
			panelStyle.borderColor = panelStyle.borderColor;
		}

		panelRenderComponent.SetStyle(panelStyle);
	}

	void LabeledButton::IsDownChanged()
	{
		UpdateColor();
	}
	void LabeledButton::IsMouseOverChanged()
	{
		UpdateColor();

		if (buttonComponent.IsMouseOver())
			Input::SetCursorType(Input::CursorType::Pointer);
		else
			Input::SetCursorType(Input::CursorType::Default);
	}

	void LabeledButton::FinalScaleUpdated(Node&)
	{
		MarkRenderDataDirty();
	}

	void LabeledButton::FinalTransformUpdated(Node& node)
	{
		MarkRenderDataDirty();

		auto transform = GetFinalTransform();
		float finalScale = GetFinalScale();
		textRenderComponent.SetClipRect({
			Vec2f(style.panelStyle.borderThickness) * finalScale,
			transform.size - Vec2f(style.panelStyle.borderThickness) * finalScale
			});
	}
	void LabeledButton::Pressed()
	{
		if (pressedCallback)
			pressedCallback();
	}
}
