#include "pch.h"
#include "BlazeEngine/UI/Core/Screen.h"
#include <BlazeEngine/UI/Graphics/SimpleScreenGraphicsCache.h>
#include <ranges>

#include "BlazeEngine/UI/Core/Engine.h"

namespace Blaze::UI
{
	Screen::Screen(Engine& engine)
		: Node(*this), engine(engine)
	{
		SetTransform({
			.position = { 0.0f, 0.0f},
			.parentPivot = { 0.0f, 0.0f},
			.pivot = { 0.0f, 0.0f },
			.size =  { 0.0f, 0.0f },
			.rotation = 0.0f
		});
		engine.AddScreen(*this);
	}
	Screen::~Screen()
	{
		(void)Destroyed(*this);
		engine.RemoveScreen(*this);
	}
	Node::HitStatus Screen::HitTest(Vec2f screenPos)
	{
		return HitStatus::NotHit;
	}
	bool Screen::Raycast(Vec2f screenPos, Array<Node&>& hitNodes)
	{
		for (auto& node : std::ranges::reverse_view(GetTree()))
		{
			if (!node.IsEnabled())
				continue;

			Vec2f localSpacePos = node.TransformFromFinalToLocalSpace(screenPos);

			HitStatus newHit = node.HitTest(localSpacePos);

			if (newHit != HitStatus::NotHit)
				hitNodes.AddBack(node);

			if (newHit == HitStatus::HitBlocking)
				return true;
		}

		return false;
	}
	void Screen::Update()
	{
		constexpr NodeFinalTransform topTransform{
				.position = { 0.0f, 0.0f },
				.size = { 0.0f, 0.0f },
				.rotation = 0.0f,
				.right = { 1.0f, 0.0f}
		};

		CleanSubtree(*this, 1.0f, topTransform);
	}
	void Screen::OnNodeEnabledStateChanged(Node& node)
	{
		SubtreeEnabledStateChanged(SubtreeEnabledStateChangedSignal{ .screen = *this, .node = node });
	}
	void Screen::OnNodeCreated(Node& node)
	{
		NodeCreated(NodeCreatedSignal{ .screen = *this, .node = node });
	}
	void Screen::OnNodeDestroyed(Node& node)
	{
		NodeDestroyed(NodeDestroyedSignal{ .screen = *this, .node = node });
	}

	void Screen::CleanSubtree(Node& root, float parentScale, const NodeFinalTransform& parentTransform)
	{
		if (!root.enabled)
			return;

		if (root.transformDirty)
		{
			root.UpdateTransform();
			root.transformDirty = false;
		}

		if (root.finalTransformDirty)
		{
			UpdateSubtree(root, parentScale, parentTransform);
		}
		else
		{
			CleanNodeRenderData(root);

			if (root.descendantFinalTransformDirty || root.descendantRenderDataDirty || root.descendantTransformDirty)
			{
				for (auto& child : root.children)
					CleanSubtree(child, root.finalScale, root.finalTransform);

				root.descendantFinalTransformDirty = false;
				root.descendantRenderDataDirty = false;
				root.descendantTransformDirty = false;
			}
		}
	}
	void Screen::UpdateSubtree(Node& root, float parentScale, const NodeFinalTransform& parentTransform)
	{
		if (!root.enabled)
			return;

		CleanNodeFinalScale(root, parentScale);
		CleanNodeTransform(root);
		UpdateNodeFinalTransform(root, parentTransform);
		CleanNodeRenderData(root);

		for (auto& child : root.children)
			UpdateSubtree(child, root.finalScale, root.finalTransform);

		root.descendantFinalTransformDirty = false;
		root.descendantRenderDataDirty = false;
		root.descendantTransformDirty = false;
	}
	void Screen::CleanNodeFinalScale(Node& node, float parentScale)
	{
		const float newFinalScale = node.scale * parentScale;
		if (node.finalScale != newFinalScale)
		{
			node.finalScale = newFinalScale;
			(void)node.FinalScaleUpdated(node);
		}
	}
	void Screen::CleanNodeTransform(Node& node)
	{
		if (!node.transformDirty)
			return;

		node.UpdateTransform();
		node.transformDirty = false;
	}
	void Screen::UpdateNodeFinalTransform(Node& node, const NodeFinalTransform& parentTransform)
	{
		NodeFinalTransform newFinalTransform;

		newFinalTransform.size = node.transform.size * node.finalScale;
		newFinalTransform.rotation = node.transform.rotation + parentTransform.rotation;

		Vec2f parentRelativeRight = { Math::Cos(node.transform.rotation), Math::Sin(node.transform.rotation) };
		Vec2f parentRelativeUp = { -parentRelativeRight.y, parentRelativeRight.x };

		Vec2f parentRight = parentTransform.Right();
		Vec2f parentUp = parentTransform.Up();

		Vec2f offset = -newFinalTransform.size * node.transform.pivot;
		Vec2f parentRelativePos =
			node.transform.parentPivot * parentTransform.size + node.transform.position * node.finalScale +
			parentRelativeRight * offset.x + parentRelativeUp * offset.y;

		newFinalTransform.position =
			parentTransform.position +
			parentRight * parentRelativePos.x + parentUp * parentRelativePos.y;

		newFinalTransform.right = { Math::Cos(newFinalTransform.rotation), Math::Sin(newFinalTransform.rotation) };

		if (std::abs(newFinalTransform.right.x) == 1 || std::abs(newFinalTransform.right.y) == 1)
		{
			newFinalTransform.position.x = Math::Ceil(newFinalTransform.position.x);
			newFinalTransform.position.y = Math::Ceil(newFinalTransform.position.y);
		}

		node.finalTransform = newFinalTransform;

		node.finalTransformDirty = false;
		(void)node.FinalTransformUpdated(node);

		node.renderDataDirty = true;
	}
	void Screen::CleanNodeRenderData(Node& node)
	{
		if (!node.renderDataDirty)
			return;

		node.UpdateRenderData();
		node.renderDataDirty = false;
	}
}
