#pragma once
#include "BlazeEngine/UI/Input/InputComponent.h"
#include "BlazeEngine/UI/Components/ButtonComponent.h"
#include "BlazeEngine/UI/Components/PanelRenderComponent.h"
#include <functional>

#include "BlazeEngine/UI/Components/TextRenderComponent.h"

namespace Blaze::UI
{
	struct LabeledButtonStyle
	{
		PanelStyle panelStyle = {};
		StyleID textStyle = {};
		ColorRGBAf highlightTint = ColorRGBAf(0.2f, 0.2f, 0.2f, 0.4f);
		ColorRGBAf pressedTint = ColorRGBAf(0.1f, 0.1f, 0.1f, 0.5f);
	};
}

namespace Blaze::UI::Nodes
{
	class BLAZE_API LabeledButton : public Node
	{
	public:
		LabeledButton(Node& parent);
		LabeledButton(Node& parent, const NodeTransform& transform, const StyleID& style = { }, u8StringView text = { });
		~LabeledButton() override = default;

		void SetPressedCallback(const std::function<void()>& callback);

		void SetText(u8StringView newText);
		u8StringView GetText() const { return text; }

		void SetStyleID(StyleID newStyleID);
		void SetStyle(const LabeledButtonStyle& newStyle);
		StyleID GetStyleID() const;
		LabeledButtonStyle GetStyle() const;

		void UpdateStyles(StyleManager& styleManager) override;
		void UpdateRenderData() override;
	private:
		InputComponent inputComponent{ *this };
		ButtonComponent buttonComponent{ inputComponent };
		PanelRenderComponent panelRenderComponent{ *this };
		TextRenderComponent textRenderComponent{ *this };
		StyleID styleID;
		LabeledButtonStyle style;
		TextStyle textStyle;
		FontSizeHandle fontSize; //keeps the shaping cache of the rendered font size alive between shapes
		Vec2f textSize;
		u8String text;

		std::function<void()> pressedCallback;

		void FinalScaleUpdated(Node&);
		SIGNAL_SUBSCRIPTION(LabeledButton, FinalScaleUpdated, Node::FinalScaleUpdated);
		void FinalTransformUpdated(Node&);
		SIGNAL_SUBSCRIPTION(LabeledButton, FinalTransformUpdated, Node::FinalTransformUpdated);

		void Pressed();
		SIGNAL_SUBSCRIPTION(LabeledButton, Pressed, buttonComponent.Pressed);
		void IsDownChanged();
		SIGNAL_SUBSCRIPTION(LabeledButton, IsDownChanged, buttonComponent.IsDownChanged);
		void IsMouseOverChanged();
		SIGNAL_SUBSCRIPTION(LabeledButton, IsMouseOverChanged, buttonComponent.IsMouseOverChanged);

		void UpdateColor();
	};
}
