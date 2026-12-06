#pragma once
#include <BlazeEngine/Core/Common/Handle.h>
#include <BlazeEngine/UI/Core/Node.h>
#include <BlazeEngine/UI/Graphics/IScreenGraphicsCache.h>
#include "BlazeEngine/UI/Core/StyleManager.h"

namespace Blaze::UI
{
	class Engine;

	class BLAZE_API Screen : public Node
	{
	public:
		struct SubtreeEnabledStateChangedSignal : Signal<SubtreeEnabledStateChangedSignal>
		{
			Screen& screen;
			Node& node;
		};
		struct NodeCreatedSignal : Signal<NodeCreatedSignal>
		{
			Screen& screen;
			Node& node;
		};
		struct NodeDestroyedSignal : Signal<NodeDestroyedSignal>
		{
			Screen& screen;
			Node& node;
		};

		Signaler<SubtreeEnabledStateChangedSignal> SubtreeEnabledStateChanged;
		Signaler<NodeCreatedSignal> NodeCreated;
		Signaler<NodeDestroyedSignal> NodeDestroyed;
		Signaler<Screen&> Destroyed;

		Screen(Engine& engine);
		~Screen() override;

		HitStatus HitTest(Vec2f screenPos) override;

		bool Raycast(Vec2f screenPos, Array<Node&>& hitNodes);
		void Update();

		inline Engine& GetEngine() const { return engine; }
	private:
		Engine& engine;
		//Set while Update runs, used to report changes that aren't allowed during the update
		bool updating = false;

		void OnNodeEnabledStateChanged(Node& node);
		void OnNodeCreated(Node& node);
		void OnNodeDestroyed(Node& node);

		static void CleanSubtree(Node& root, float parentScale, const NodeFinalTransform& parentTransform, const NodeClipRect& parentChildrenClip);
		static void UpdateSubtree(Node& root, float parentScale, const NodeFinalTransform& parentTransform, const NodeClipRect& parentChildrenClip);
		static void CleanNodeFinalScale(Node& node, float parentScale);
		static void CleanNodeTransform(Node& node);
		static void UpdateNodeFinalTransform(Node& node, const NodeFinalTransform& parentTransform, const NodeClipRect& parentChildrenClip);
		static void UpdateNodeClipRect(Node& node, const NodeFinalTransform& parentTransform, const NodeClipRect& parentChildrenClip);
		static void CleanNodeRenderData(Node& node);

		friend class Engine;
		friend class Node;
		friend class Layout;
	};
}