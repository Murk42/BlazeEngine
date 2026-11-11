#pragma once
#include "BlazeEngine/UI/Input/InputComponent.h"
#include "BlazeEngine/UI/Components/ButtonComponent.h"
#include "BlazeEngine/UI/Components/PanelRenderComponent.h"
#include <functional>

namespace Blaze::UI
{
	struct PanelButtonStyle
	{
		PanelStyle panelStyle = {};
		ColorRGBAf highlightTint = ColorRGBAf(0.2f, 0.2f, 0.2f, 0.4f);
		ColorRGBAf pressedTint = ColorRGBAf(0.1f, 0.1f, 0.1f, 0.5f);
	};
}

namespace Blaze::UI::Nodes
{
	class BLAZE_API PanelButton : public Node
	{
	public:
		PanelButton(Node& parent);
		PanelButton(Node& parent, const NodeTransform& transform, const StyleID& style = { });
		~PanelButton() override = default;

		void SetPressedCallback(const std::function<void()>& callback);

		void SetStyleID(StyleID newStyleID);
		void SetStyle(const PanelButtonStyle& newStyle);
		StyleID GetStyleID() const;
		PanelButtonStyle GetStyle() const;

		void UpdateStyles(StyleManager& styleManager) override;
	private:
		InputComponent inputComponent{ *this };
		ButtonComponent buttonComponent{ inputComponent };
		PanelRenderComponent panelRenderComponent{ *this };
		StyleID styleID;
		PanelButtonStyle style;

		std::function<void()> pressedCallback;

		void FinalTransformUpdated(Node&);
		SIGNAL_SUBSCRIPTION(PanelButton, FinalTransformUpdated, Node::FinalTransformUpdated);

		void Pressed();
		SIGNAL_SUBSCRIPTION(PanelButton, Pressed, buttonComponent.Pressed);
		void IsDownChanged();
		SIGNAL_SUBSCRIPTION(PanelButton, IsDownChanged, buttonComponent.IsDownChanged);
		void IsMouseOverChanged();
		SIGNAL_SUBSCRIPTION(PanelButton, IsMouseOverChanged, buttonComponent.IsMouseOverChanged);

		void UpdateColor();
	};
}
