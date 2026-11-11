#pragma once
#include "BlazeEngine/Core/Event/EventMemberFunctionTie.h"
#include "BlazeEngine/UI/Components/PanelRenderComponent.h"

namespace Blaze::UI::Nodes
{
	class BLAZE_API Panel : public Node
	{
	public:
		Panel(Node& parent, const NodeTransform& transform = { }, StyleID styleID = { });
		~Panel() override;

		void SetStyle(StyleID styleID);
		inline const PanelStyle& GetStyle() const { return panelRenderComponent.GetStyle(); }

		void SetBlocksHitTestFlag(bool blocksHitTest);
		inline bool GetBlocksHitTestFlag() { return blocksHitTest; }

		HitStatus HitTest(Vec2f screenPosition) override;
		void UpdateStyles(StyleManager& styleManager) override;
	private:
		PanelRenderComponent panelRenderComponent{ *this };
		StyleID styleID;
		bool blocksHitTest;

		void FinalTransformUpdated(Node& node);
		SIGNAL_SUBSCRIPTION(Panel, FinalTransformUpdated, Node::FinalTransformUpdated);
	};
}