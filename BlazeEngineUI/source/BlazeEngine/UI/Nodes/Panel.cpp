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
		panelRenderComponent.SetStyle(styleManager.GetStyle<PanelStyle>(styleID));
	}
	void Panel::FinalTransformUpdated(Node& node)
	{
		panelRenderComponent.SetTransform({}, node.GetFinalTransform().size);
	}
}