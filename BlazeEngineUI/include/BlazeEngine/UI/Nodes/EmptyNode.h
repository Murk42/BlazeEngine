#pragma once
#include "BlazeEngine/UI/Core/Node.h"

namespace Blaze::UI::Nodes
{
	class BLAZE_API EmptyNode : public Node
	{
	public:
		EmptyNode(Node& node, const NodeTransform& transform = { . size = { 0, 0} });
		EmptyNode(EmptyNode& node) : EmptyNode(node, { }) { }

		HitStatus HitTest(Vec2f pos) override;
	};
}