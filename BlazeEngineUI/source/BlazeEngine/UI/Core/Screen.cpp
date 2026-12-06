#include "pch.h"
#include "BlazeEngine/UI/Core/Screen.h"
#include <BlazeEngine/UI/Graphics/SimpleScreenGraphicsCache.h>
#include <ranges>

#include "BlazeEngine/UI/Core/Engine.h"
#include "BlazeEngine/UI/Layout/Layout.h"

namespace Blaze::UI
{
	Screen::Screen(Engine& engine)
		: Node(*this), engine(engine)
	{
		isScreen = true;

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

			//The clip rect is in final units while the local space position is unscaled
			if (!node.GetClipRect().Contains(localSpacePos * node.GetFinalScale()))
				continue;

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

		updating = true;
		CleanSubtree(*this, 1.0f, topTransform, NodeClipRect::Unbounded());
		updating = false;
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

	void Screen::CleanSubtree(Node& root, float parentScale, const NodeFinalTransform& parentTransform, const NodeClipRect& parentChildrenClip)
	{
		if (!root.enabled)
			return;

		//With a dirty final transform UpdateSubtree cleans the transform, after the final scale. Otherwise it's cleaned here,
		//and a layout fitting the node to its content can make the final transform dirty
		if (!root.finalTransformDirty)
			CleanNodeTransform(root);

		if (root.finalTransformDirty)
		{
			UpdateSubtree(root, parentScale, parentTransform, parentChildrenClip);
		}
		else
		{
			CleanNodeRenderData(root);

			if (root.descendantFinalTransformDirty || root.descendantRenderDataDirty || root.descendantTransformDirty)
			{
				const NodeClipRect childrenClip = root.GetChildrenClipRect();

				for (auto& child : root.children)
					CleanSubtree(child, root.finalScale, root.finalTransform, childrenClip);

				root.descendantFinalTransformDirty = false;
				root.descendantRenderDataDirty = false;
				root.descendantTransformDirty = false;
			}
		}
	}
	void Screen::UpdateSubtree(Node& root, float parentScale, const NodeFinalTransform& parentTransform, const NodeClipRect& parentChildrenClip)
	{
		if (!root.enabled)
			return;

		CleanNodeFinalScale(root, parentScale);
		CleanNodeTransform(root);
		UpdateNodeFinalTransform(root, parentTransform, parentChildrenClip);
		CleanNodeRenderData(root);

		const NodeClipRect childrenClip = root.GetChildrenClipRect();

		for (auto& child : root.children)
			UpdateSubtree(child, root.finalScale, root.finalTransform, childrenClip);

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

			//Item sizes are in local units, but what items draw depends on the final scale (e.g. text is shaped at it), so the
			//layout measures them again. This is called right before the node's transform step, or by a layout measuring
			//the node, in which case the node is reached later in this update
			if (node.layout != nullptr)
				node.transformDirty = true;

			(void)node.FinalScaleUpdated(node);
		}
	}
	void Screen::CleanNodeTransform(Node& node)
	{
		if (!node.transformDirty)
			return;

		node.UpdateTransform();

		//Sizes the node (if it fits its content and isn't an item) and places its items, before the final transforms of
		//the node and its children are computed
		if (node.layout != nullptr)
			node.layout->Arrange();

		//Cleared after the layout, so that marks made while measuring the items don't leave the node dirty
		node.transformDirty = false;
	}
	void Screen::UpdateNodeFinalTransform(Node& node, const NodeFinalTransform& parentTransform, const NodeClipRect& parentChildrenClip)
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

		//Must be done before FinalTransformUpdated is called so that handlers see the new clip rect
		UpdateNodeClipRect(node, parentTransform, parentChildrenClip);

		node.finalTransformDirty = false;
		(void)node.FinalTransformUpdated(node);

		node.renderDataDirty = true;
	}
	void Screen::UpdateNodeClipRect(Node& node, const NodeFinalTransform& parentTransform, const NodeClipRect& parentChildrenClip)
	{
		//Screen nodes reset clipping for themselves and their subtree
		if (node.isScreen)
		{
			node.clipRect = NodeClipRect::Unbounded();
			return;
		}

		//The parent clip can only be carried over exactly if the node's rotation relative to the parent is a multiple
		//of 90 degrees. Otherwise the parent clip is dropped
		const float quarterTurns = node.transform.rotation / (static_cast<float>(Math::PI) * 0.5f);
		const float roundedQuarterTurns = std::round(quarterTurns);

		if (std::abs(quarterTurns - roundedQuarterTurns) > 1e-4f)
		{
			node.clipRect = NodeClipRect::Unbounded();
			return;
		}

		//Exact axis directions of the node's frame expressed in the parent's frame
		int quarterTurnIndex = static_cast<int>(roundedQuarterTurns) % 4;
		if (quarterTurnIndex < 0)
			quarterTurnIndex += 4;

		static const Vec2f rightTable[4] = { { 1.0f, 0.0f }, { 0.0f, 1.0f }, { -1.0f, 0.0f }, { 0.0f, -1.0f } };
		const Vec2f relativeRight = rightTable[quarterTurnIndex];
		const Vec2f relativeUp = { -relativeRight.y, relativeRight.x };

		//Offset of the node's origin from the parent's origin, in the parent's frame
		const Vec2f screenSpaceOffset = node.finalTransform.position - parentTransform.position;
		const Vec2f offset = { parentTransform.Right().DotProduct(screenSpaceOffset), parentTransform.Up().DotProduct(screenSpaceOffset) };

		//Clip rect relative to the node's origin, still along the parent's axes
		const Vec2f min = parentChildrenClip.min - offset;
		const Vec2f max = parentChildrenClip.max - offset;

		//Map into the node's axes. Since the mapping only swaps and negates axes the corners map to corners
		const Vec2f a = { relativeRight.DotProduct(min), relativeUp.DotProduct(min) };
		const Vec2f b = { relativeRight.DotProduct(max), relativeUp.DotProduct(max) };

		node.clipRect = {
			.min = { a.x < b.x ? a.x : b.x, a.y < b.y ? a.y : b.y },
			.max = { a.x > b.x ? a.x : b.x, a.y > b.y ? a.y : b.y }
		};
	}
	void Screen::CleanNodeRenderData(Node& node)
	{
		if (!node.renderDataDirty)
			return;

		node.UpdateRenderData();
		node.renderDataDirty = false;
	}
}
