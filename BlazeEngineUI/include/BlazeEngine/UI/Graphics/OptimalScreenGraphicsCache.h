#pragma once
#include <BlazeEngine/UI/Graphics/IScreenGraphicsCache.h>

namespace Blaze::UI
{
	class OptimalScreenGraphicsCache : public IScreenGraphicsCache
	{
	public:
		OptimalScreenGraphicsCache();
		~OptimalScreenGraphicsCache();

		void MarkDirty() override;

		void Order(ArrayView<Node&> root) override;

		ArrayView<RenderGroup> GetRenderGroups() const override;
		ArrayView<RenderItem> GetRenderQueue() const override;
	private:
		struct UINodeCache;
		struct Node;
		struct NodeRenderPreGroup;

		bool dirty;
		Array<RenderGroup> renderGroups;
		Array<RenderItem> renderQueue;

		bool DoIntersect(Node* n1, Node* n2);
		void AddNode(UI::Node& node, Array<Node>& arr);
		void AddNodesRecursive(UI::Node& node, Array<Node>& arr);
		void AddNodes(UI::Node& root, Array<Node>& nodes);
		void PromoteNodes(Array<Node>& arr);
		Array<NodeRenderPreGroup> CreatePreGroups(const Array<Node>& renderOrder);
		void CombinePreGroups(Array<NodeRenderPreGroup>& preGroups);
		void CreateGroupsAndQueue(const Array<NodeRenderPreGroup>& preGroups, Array<RenderGroup>& renderGroups, Array<RenderItem>& queue);
	};
}