#include "pch.h"
#include "BlazeEngine/UI/Nodes/Panel.h"

namespace Blaze::UI::Nodes
{
	Panel::Panel(Node& parent, const NodeTransform& transform, StyleID styleID)
		: Node(parent, transform), blocksHitTest(true)
	{
		SetStyle(styleID);
	}
	Panel::~Panel() = default;
	void Panel::SetStyle(StyleID styleID)
	{
		this->styleID = styleID;
	}
	void Panel::SetBlocksHitTestFlag(bool blocksHitTest)
	{
		this->blocksHitTest = blocksHitTest;
	}
	Node::HitStatus Panel::HitTest(Vec2f screenPosition)
	{
		return blocksHitTest ? Node::HitTest(screenPosition) : HitStatus::NotHit;
	}
	void Panel::UpdateStyles(StyleManager& styleManager)
	{
		const PanelStyle& style = styleManager.GetStyle<PanelStyle>(styleID);
		panelRenderComponent.SetStyle(style);

		//Children are clipped to the inner line of the border
		const float border = style.borderThickness;
		SetChildrenClip({ .offsetMin = Vec2f(border, border), .offsetMax = Vec2f(-border, -border) });
	}
	void Panel::FinalTransformUpdated(Node& node)
	{
		panelRenderComponent.SetTransform({}, node.GetFinalTransform().size);
	}
}