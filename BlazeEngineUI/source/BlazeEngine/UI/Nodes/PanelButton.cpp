#include "pch.h"
#include "BlazeEngine/UI/Nodes/PanelButton.h"
#include "BlazeEngine/Runtime/IO/Input.h"

namespace Blaze::UI::Nodes
{
	PanelButton::PanelButton(Node& parent)
		: Node(parent)
	{
	}
	PanelButton::PanelButton(Node& parent, const NodeTransform& transform, const StyleID& style)
		: Node(parent, transform), styleID(style)
	{
	}
	void PanelButton::SetPressedCallback(const std::function<void()>& callback)
	{
		this->pressedCallback = callback;
	}
	void PanelButton::SetStyleID(StyleID newStyleID)
	{
		this->styleID = newStyleID;
	}
	void PanelButton::SetStyle(const PanelButtonStyle& newStyle)
	{
		this->styleID = StyleID();
		this->style = newStyle;
		UpdateColor();
	}
	StyleID PanelButton::GetStyleID() const
	{
		return styleID;
	}
	PanelButtonStyle PanelButton::GetStyle() const
	{
		return style;
	}
	void PanelButton::UpdateStyles(StyleManager& styleManager)
	{
		if (styleID != StyleID())
		{
			style = styleManager.GetStyle<PanelButtonStyle>(styleID);
			UpdateColor();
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
	void PanelButton::UpdateColor()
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
	void PanelButton::IsDownChanged()
	{
		UpdateColor();
	}
	void PanelButton::IsMouseOverChanged()
	{
		UpdateColor();

		if (buttonComponent.IsMouseOver())
			Input::SetCursorType(Input::CursorType::Pointer);
		else
			Input::SetCursorType(Input::CursorType::Default);
	}

	void PanelButton::FinalTransformUpdated(Node& node)
	{
		const auto& finalTransform = GetFinalTransform();
		panelRenderComponent.SetTransform({}, finalTransform.size);
	}
	void PanelButton::Pressed()
	{
		if (pressedCallback)
			pressedCallback();
	}
}